#!/usr/bin/env bash
set -euo pipefail

usage() {
  cat <<'EOF'
Revert or remove the last N commits on a branch.

Usage: revert-commits.sh [--count N] [options]

Options:
  --count N        Number of commits to go back from the branch tip (required, >= 1,
                   unless --interactive is used or the script is run with no arguments in a terminal)
  --mode MODE      revert (default): create one revert commit, safe for shared branches
                   reset: drop the commits with git reset --hard and force-push
  --branch NAME    Branch to operate on (default: current branch)
  --remote NAME    Remote to push to (default: origin)
  --push           Push the result to the remote
  --dry-run        Show what would happen without changing anything
  --confirm-reset  Required for --mode reset (destructive, rewrites history)
  -i, --interactive
                   Prompt for every option (branch, count, mode, push, dry-run, confirmation)
  -h, --help       Show this help

When run without arguments in an interactive terminal, interactive mode is enabled
automatically. Supplied options become prompt defaults. The script never prompts when
called with explicit arguments from automation or the GitHub action.

Examples:
  revert-commits.sh
  revert-commits.sh --count 2 --dry-run
  revert-commits.sh --count 2 --branch dev --push
  revert-commits.sh --count 1 --mode reset --confirm-reset --push
EOF
}

die() {
  echo "error: $*" >&2
  exit 1
}

PROMPT_RESULT=""
REPLY_BOOL=""
BRANCH_SELECTION=""
MODE_SELECTION=""
COUNT_SELECTION=""

prompt_line() {
  local label="$1" default="${2:-}" reply
  if [ -n "$default" ]; then
    printf '%s [%s]: ' "$label" "$default" >&2
  else
    printf '%s: ' "$label" >&2
  fi
  if ! IFS= read -r reply; then
    printf '\n' >&2
    die "no input available for prompt '$label' (interactive mode requires a terminal or piped input)"
  fi
  reply="${reply%$'\r'}"
  if [ -z "$reply" ]; then
    reply="$default"
  fi
  PROMPT_RESULT="$reply"
}

prompt_yes_no() {
  local label="$1" default="$2" hint reply
  if [ "$default" = true ]; then hint="Y/n"; else hint="y/N"; fi
  while :; do
    printf '%s [%s]: ' "$label" "$hint" >&2
    if ! IFS= read -r reply; then
      printf '\n' >&2
      die "no input available for prompt '$label' (interactive mode requires a terminal or piped input)"
    fi
    reply=$(printf '%s' "$reply" | tr '[:upper:]' '[:lower:]' | tr -d '[:space:]')
    if [ -z "$reply" ]; then
      REPLY_BOOL="$default"
      return 0
    fi
    case "$reply" in
      y|yes) REPLY_BOOL=true; return 0 ;;
      n|no) REPLY_BOOL=false; return 0 ;;
      *) printf 'Please answer y or n.\n' >&2 ;;
    esac
  done
}

select_branch_interactive() {
  local default_branch="$1" current="" b rb name label
  local names=() labels=() found
  current=$(git rev-parse --abbrev-ref HEAD 2>/dev/null || true)
  while IFS= read -r b; do
    [ -n "$b" ] || continue
    names+=("$b")
    if [ "$b" = "$current" ]; then labels+=("$b (current)"); else labels+=("$b"); fi
  done < <(git for-each-ref --format='%(refname:short)' refs/heads)
  while IFS= read -r rb; do
    [ -n "$rb" ] || continue
    name="$rb"
    if [[ "$rb" == "$remote/"* ]]; then name="${rb#"$remote/"}"; fi
    found=false
    for b in "${names[@]}"; do
      if [ "$b" = "$name" ]; then found=true; break; fi
    done
    [ "$found" = false ] || continue
    names+=("$name")
    labels+=("$rb")
  done < <(git for-each-ref --format='%(refname:short)' "refs/remotes/$remote" | grep -v '/HEAD$' || true)
  if [ "${#names[@]}" -eq 0 ]; then
    die "no branches found; does this repository have any commits?"
  fi
  echo "Branches:" >&2
  local i
  for i in "${!names[@]}"; do
    printf '  %d) %s\n' "$((i + 1))" "${labels[$i]}" >&2
  done
  local default_name="$default_branch"
  found=false
  for b in "${names[@]}"; do
    if [ "$b" = "$default_name" ]; then found=true; break; fi
  done
  if [ -z "$default_name" ] || [ "$found" = false ]; then
    default_name="${names[0]}"
  fi
  while :; do
    prompt_line "Select branch (number or name)" "$default_name"
    local answer="$PROMPT_RESULT"
    if [[ "$answer" =~ ^[0-9]+$ ]]; then
      local idx=$((answer - 1))
      if [ "$idx" -ge 0 ] && [ "$idx" -lt "${#names[@]}" ]; then
        BRANCH_SELECTION="${names[$idx]}"
        return 0
      fi
      echo "Invalid branch number." >&2
      continue
    fi
    name="$answer"
    if [[ "$name" == "$remote/"* ]]; then name="${name#"$remote/"}"; fi
    for b in "${names[@]}"; do
      if [ "$b" = "$name" ]; then
        BRANCH_SELECTION="$name"
        return 0
      fi
    done
    echo "Unknown branch '$answer'." >&2
  done
}

select_count_interactive() {
  local default_count="$1" total max default
  total=$(git rev-list --count HEAD)
  max=$((total - 1))
  if [ "$max" -lt 1 ]; then
    die "cannot go back any commits: branch has $total commit(s) (need at least 2)"
  fi
  echo "Recent commits:" >&2
  git log --oneline -10 | sed 's/^/  /' >&2
  default="${default_count:-1}"
  if ! [[ "$default" =~ ^[0-9]+$ ]] || [ "$default" -lt 1 ] || [ "$default" -gt "$max" ]; then
    default=1
  fi
  while :; do
    prompt_line "How many commits to go back from the tip? (1-$max)" "$default"
    case "$PROMPT_RESULT" in
      *[!0-9]*) ;;
      *)
        if [ "$PROMPT_RESULT" -ge 1 ] && [ "$PROMPT_RESULT" -le "$max" ]; then
          COUNT_SELECTION="$PROMPT_RESULT"
          return 0
        fi
        ;;
    esac
    echo "Please enter a whole number between 1 and $max." >&2
  done
}

select_mode_interactive() {
  local default_mode="$1" default
  if [ "$default_mode" = reset ]; then default=2; else default=1; fi
  {
    echo "Mode:"
    echo "  1) revert - create one revert commit (safe for shared branches)"
    echo "  2) reset  - drop the commits and force-push (rewrites history)"
  } >&2
  while :; do
    prompt_line "Select mode" "$default"
    case "$(printf '%s' "$PROMPT_RESULT" | tr '[:upper:]' '[:lower:]')" in
      1|revert) MODE_SELECTION=revert; return 0 ;;
      2|reset) MODE_SELECTION=reset; return 0 ;;
      *) echo "Please enter 1 for revert or 2 for reset." >&2 ;;
    esac
  done
}

count_given=false
count=""
mode="revert"
branch=""
remote="origin"
push=false
dry_run=false
confirm_reset=false
interactive_forced=false

while [ $# -gt 0 ]; do
  case "$1" in
    --count|--mode|--branch|--remote)
      [ $# -ge 2 ] || die "$1 requires a value"
      case "$1" in
        --count) count="$2"; count_given=true ;;
        --mode) mode="$2" ;;
        --branch) branch="$2" ;;
        --remote) remote="$2" ;;
      esac
      shift 2
      ;;
    --push) push=true; shift ;;
    --dry-run) dry_run=true; shift ;;
    --confirm-reset) confirm_reset=true; shift ;;
    -i|--interactive) interactive_forced=true; shift ;;
    -h|--help) usage; exit 0 ;;
    *) die "unknown option: $1 (use --help)" ;;
  esac
done

if [ "$count_given" = true ]; then
  case "$count" in
    ''|*[!0-9]*) die "--count must be a positive integer (got '$count')" ;;
  esac
  [ "$count" -ge 1 ] || die "--count must be at least 1"
fi
case "$mode" in
  revert|reset) ;;
  *) die "--mode must be 'revert' or 'reset' (got '$mode')" ;;
esac

interactive=false
if [ "$interactive_forced" = true ]; then
  interactive=true
elif [ "$count_given" = false ] && [ -t 0 ] && [ -t 1 ] && [ -z "${CI:-}" ]; then
  interactive=true
fi

if [ "$interactive" != true ]; then
  if [ "$count_given" != true ]; then
    die "--count is required (use --help, or run with --interactive / no arguments in a terminal)"
  fi
  if [ "$mode" = reset ] && [ "$confirm_reset" != true ] && [ "$dry_run" != true ]; then
    die "--mode reset drops commits and rewrites history; pass --confirm-reset to proceed"
  fi
fi

git rev-parse --is-inside-work-tree >/dev/null 2>&1 || die "not inside a git repository"
cd "$(git rev-parse --show-toplevel)"

if [ "$interactive" != true ] && [ "$dry_run" != true ] && [ -n "$(git status --porcelain)" ]; then
  die "working tree has uncommitted changes; commit or stash them first"
fi

if [ "$interactive" = true ]; then
  select_branch_interactive "$branch"
  branch="$BRANCH_SELECTION"
fi

if [ -n "$branch" ]; then
  current=$(git rev-parse --abbrev-ref HEAD)
  if [ "$current" != "$branch" ]; then
    if git show-ref --verify --quiet "refs/heads/$branch"; then
      git checkout "$branch"
    elif git show-ref --verify --quiet "refs/remotes/$remote/$branch"; then
      git checkout -B "$branch" "$remote/$branch"
    else
      git fetch "$remote" "$branch"
      git checkout -B "$branch" FETCH_HEAD
    fi
  fi
fi

target_branch="$branch"
if [ -z "$target_branch" ]; then
  target_branch=$(git rev-parse --abbrev-ref HEAD)
  [ "$target_branch" != "HEAD" ] || die "detached HEAD; pass --branch to select the branch to operate on"
fi

if [ "$interactive" = true ]; then
  select_count_interactive "$count"
  count="$COUNT_SELECTION"
  select_mode_interactive "$mode"
  mode="$MODE_SELECTION"
  prompt_yes_no "Push to $remote/$target_branch?" "$push"
  push="$REPLY_BOOL"
  prompt_yes_no "Dry run only (preview, no changes)?" "$dry_run"
  dry_run="$REPLY_BOOL"
  if [ "$mode" = reset ] && [ "$confirm_reset" != true ] && [ "$dry_run" != true ]; then
    while :; do
      prompt_line "Type 'reset' to confirm destructive history rewrite (or 'no' to cancel)" ""
      case "$PROMPT_RESULT" in
        reset) confirm_reset=true; break ;;
        ""|no|n|N) die "aborted, no changes made" ;;
        *) echo "Please type 'reset' to confirm or 'no' to cancel." >&2 ;;
      esac
    done
  fi
  if [ "$dry_run" != true ] && [ -n "$(git status --porcelain)" ]; then
    die "working tree has uncommitted changes; commit or stash them first"
  fi
else
  [ -n "$count" ] || die "--count is required (use --help)"
fi

if ! git rev-parse --verify --quiet "HEAD~$count^{commit}" >/dev/null; then
  total=$(git rev-list --count HEAD)
  die "cannot go back $count commit(s): branch has $total commit(s) (need at least $((count + 1)))"
fi
base_sha=$(git rev-parse "HEAD~$count^{commit}")

if [ "$mode" = revert ]; then
  merges=$(git rev-list --count --merges "$base_sha..HEAD")
  if [ "$merges" -gt 0 ]; then
    die "cannot revert: the last $count commit(s) include $merges merge commit(s); revert them manually or use --mode reset"
  fi
fi

if [ "$dry_run" = true ]; then
  echo "dry run: no changes made"
  echo "branch: $target_branch"
  if [ "$mode" = revert ]; then
    echo "would revert the last $count commit(s) with one revert commit:"
  else
    echo "would reset $target_branch to $base_sha and drop the last $count commit(s):"
  fi
  git log --oneline "$base_sha..HEAD" | sed 's/^/  /'
  if [ "$push" = true ]; then
    echo "would push to $remote/$target_branch"
  fi
  exit 0
fi

if [ "$interactive" = true ]; then
  echo "Plan:"
  echo "  branch: $target_branch"
  if [ "$mode" = revert ]; then
    echo "  action: revert the last $count commit(s) with one revert commit"
  else
    echo "  action: reset $target_branch to $base_sha and drop the last $count commit(s)"
  fi
  echo "  commits:"
  git log --oneline "$base_sha..HEAD" | sed 's/^/    /'
  if [ "$push" = true ]; then
    echo "  push: yes ($remote/$target_branch)"
  else
    echo "  push: no"
  fi
  prompt_yes_no "Proceed?" "false"
  if [ "$REPLY_BOOL" != true ]; then
    die "aborted, no changes made"
  fi
fi

orig_sha=$(git rev-parse HEAD)

if [ "$mode" = revert ]; then
  if ! git revert --no-commit "$base_sha..HEAD"; then
    git revert --abort >/dev/null 2>&1 || true
    die "git revert failed (conflict?); aborted, no changes made"
  fi
  if git diff --cached --quiet; then
    git revert --abort >/dev/null 2>&1 || true
    die "reverting the last $count commit(s) produces no changes; nothing to commit"
  fi
  if [ "$count" -eq 1 ]; then
    subject="Revert \"$(git log -1 --format=%s HEAD)\""
  else
    subject="Revert last $count commits"
  fi
  body="This reverts the following commits:"$'\n'"$(git log --format='- %h %s' "$base_sha..HEAD")"
  git commit -m "$subject" -m "$body"
else
  git reset --hard "$base_sha"
fi

if [ "$push" = true ]; then
  if [ "$mode" = reset ]; then
    ls_rc=0
    git ls-remote --exit-code --heads "$remote" "$target_branch" >/dev/null 2>&1 || ls_rc=$?
    if [ "$ls_rc" -eq 0 ]; then
      git push --force-with-lease="refs/heads/$target_branch:$orig_sha" "$remote" "HEAD:refs/heads/$target_branch"
    elif [ "$ls_rc" -eq 2 ]; then
      git push "$remote" "HEAD:refs/heads/$target_branch"
    else
      die "could not inspect $remote/$target_branch (git ls-remote exit code $ls_rc)"
    fi
  else
    git push "$remote" "HEAD:refs/heads/$target_branch"
  fi
else
  echo "not pushing (pass --push to update $remote/$target_branch)"
fi
