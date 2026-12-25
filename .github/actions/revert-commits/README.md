# Revert commits

Revert or drop the last N commits on a branch. Works locally on Windows (PowerShell 5.1+) and
Linux/macOS/Git Bash, and as a reusable GitHub action/workflow from any repository.

The work is done by standalone scripts:

- [revert-commits.ps1](../../scripts/revert-commits.ps1) (Windows)
- [revert-commits.sh](../../scripts/revert-commits.sh) (Linux/macOS/Git Bash)
- [revert-commits.bat](../../scripts/revert-commits.bat) (Windows batch wrapper for the PowerShell script)

## Modes

- `revert` (default, safe): creates a single revert commit that undoes the last N commits, then
  pushes it normally. Safe for shared branches. Fails cleanly (aborts, no changes made) on
  conflicts and rejects ranges containing merge commits.
- `reset` (destructive): drops the last N commits with `git reset --hard` and pushes with
  `--force-with-lease`. Rewrites history; requires an explicit confirmation flag/input.

## Local use

### Interactive mode

Run a script with no arguments in a terminal (or pass `-Interactive` / `--interactive`) to be
guided through every choice:

1. Select the branch from a numbered list of local and remote branches.
2. Choose how many commits to go back after seeing the recent commit log.
3. Select `revert` or `reset`.
4. Answer whether to push and whether to do a dry run.
5. For `reset`, type `reset` to confirm the destructive history rewrite.
6. Review the plan and answer `Proceed?`.

Supplied parameters become prompt defaults, and a final `Proceed?` confirmation is required
before anything changes. Invalid answers re-prompt.

```powershell
# Guided prompts for everything
.\.github\scripts\revert-commits.ps1

# Guided prompts with some defaults filled in
.\.github\scripts\revert-commits.ps1 -Count 2 -Branch dev
```

```bat
rem Same through the batch wrapper (also double-clickable from Explorer)
.github\scripts\revert-commits.bat

rem Arguments are forwarded to the PowerShell script
.github\scripts\revert-commits.bat -Count 2 -Branch dev
```

The batch wrapper prefers `pwsh` when installed, falls back to Windows PowerShell
(`powershell`), and propagates the PowerShell script's exit code.

```bash
# Guided prompts for everything
bash .github/scripts/revert-commits.sh

# Guided prompts with some defaults filled in
bash .github/scripts/revert-commits.sh --count 2 --branch dev
```

Interactive mode is never used by the action or workflow: those invoke the scripts with
explicit options and no terminal input, so they remain fully non-interactive. When stdin is
not a terminal and `--count` is omitted, the scripts fail instead of waiting for input.

### Non-interactive mode

Windows PowerShell:

```powershell
# Preview reverting the last 2 commits on the current branch
.\.github\scripts\revert-commits.ps1 -Count 2 -DryRun

# Revert the last 2 commits on branch dev and push
.\.github\scripts\revert-commits.ps1 -Count 2 -Branch dev -Push

# Drop the last commit on branch dev (history rewrite)
.\.github\scripts\revert-commits.ps1 -Count 1 -Branch dev -Mode reset -ConfirmReset -Push
```

The same options work through the batch wrapper, e.g.
`.github\scripts\revert-commits.bat -Count 2 -Branch dev -DryRun`.

Linux/macOS/Git Bash (run with `bash`, or `chmod +x` first):

```bash
# Preview reverting the last 2 commits on the current branch
bash .github/scripts/revert-commits.sh --count 2 --dry-run

# Revert the last 2 commits on branch dev and push
bash .github/scripts/revert-commits.sh --count 2 --branch dev --push

# Drop the last commit on branch dev (history rewrite)
bash .github/scripts/revert-commits.sh --count 1 --branch dev --mode reset --confirm-reset --push
```

Script options: `count`, `mode`, `branch`, `remote` (default `origin`), `push`, `dry-run`,
`confirm-reset`, `interactive`. The working tree must be clean; without `push` the change
stays local.

## Composite action

Add this to any repository's workflow to use the action directly (works on `ubuntu-latest`,
`windows-latest` or any runner label):

```yaml
name: Revert commits
on:
  workflow_dispatch:
    inputs:
      branch:
        description: Branch to operate on (empty = current)
        type: string
        default: ""
      count:
        description: Number of commits to revert
        type: string
        default: "1"
      mode:
        description: revert or reset
        type: choice
        options: [revert, reset]
        default: revert
      confirm_reset:
        description: Required for reset mode
        type: boolean
        default: false

permissions:
  contents: write

jobs:
  revert:
    runs-on: ubuntu-latest
    steps:
      - uses: alex47exe/gse_fork/.github/actions/revert-commits@dev
        with:
          count: ${{ inputs.count }}
          branch: ${{ inputs.branch }}
          mode: ${{ inputs.mode }}
          confirm_reset: ${{ inputs.confirm_reset }}
```

Action inputs: `count`, `mode`, `branch`, `push` (default `true`), `dry_run` (default `false`),
`confirm_reset` (default `false`), `token` (default `github.token`), `author_name`/`author_email`
(default `github-actions[bot]`). The action checks out the repository itself with full history.
The action is interactive through its inputs: it passes them to the script as explicit options,
so the script never prompts on a runner.

## Reusable workflow

Call the ready-made workflow from any repository:

```yaml
jobs:
  revert:
    permissions:
      contents: write
    uses: alex47exe/gse_fork/.github/workflows/revert-commits.yml@dev
    with:
      branch: dev
      count: "2"
      mode: revert
      confirm_reset: false
```

The same workflow can be run directly from the **Actions** tab of this repository
(`workflow_dispatch`), where the branch can be picked either in the "Use workflow from" selector
or in the `branch` input. Inputs: `branch`, `count`, `mode`, `push`, `dry_run`, `confirm_reset`,
`runner` (default `ubuntu-latest`).

## Notes

- Callers need `permissions: contents: write`. Protected branches may require a PAT passed as
  `secrets.token` in the reusable workflow (or the `token` input on the composite action).
- `revert` pushes a normal (non-force) commit, so concurrent remote changes are rejected rather
  than overwritten. `reset` uses `--force-with-lease` pinned to the commit the action started
  from, so it also refuses to overwrite remote changes it did not see.
- Remote references use `@dev`; pin to a commit SHA or tag if you need a stable version.
