<#
.SYNOPSIS
Revert or remove the last N commits on a branch.

.DESCRIPTION
Reverts (default) or drops (reset) the last N commits from the tip of a branch,
optionally pushing the result. Compatible with Windows PowerShell 5.1 and PowerShell 7+.

When -Interactive is passed, or when the script is started without any arguments on an
interactive terminal, it prompts for the branch, number of commits, mode, push and
confirmation. Parameters that are supplied are used as prompt defaults. With explicit
arguments (as used by the GitHub action) the script never prompts.

.PARAMETER Count
Number of commits to go back from the branch tip. Must be at least 1.

.PARAMETER Mode
revert (default): create one revert commit, safe for shared branches.
reset: drop the commits with git reset --hard and force-push (destructive).

.PARAMETER Branch
Branch to operate on. Defaults to the current branch.

.PARAMETER Remote
Remote to push to. Defaults to origin.

.PARAMETER Push
Push the result to the remote.

.PARAMETER DryRun
Show what would happen without changing anything.

.PARAMETER ConfirmReset
Required for -Mode reset (destructive, rewrites history).

.PARAMETER Interactive
Prompt for every option (branch, count, mode, push, dry-run and confirmation).
Enabled automatically when no arguments are supplied on an interactive terminal.

.EXAMPLE
.\revert-commits.ps1

.EXAMPLE
.\revert-commits.ps1 -Count 2 -DryRun

.EXAMPLE
.\revert-commits.ps1 -Count 2 -Branch dev -Push

.EXAMPLE
.\revert-commits.ps1 -Count 1 -Mode reset -ConfirmReset -Push
#>
[CmdletBinding()]
param(
    [int]$Count = 0,

    [ValidateSet('revert', 'reset')]
    [string]$Mode = 'revert',

    [string]$Branch = '',

    [string]$Remote = 'origin',

    [switch]$Push,

    [switch]$DryRun,

    [switch]$ConfirmReset,

    [switch]$Interactive
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

function Invoke-GitExitCode {
    param([Parameter(Mandatory = $true)][string[]]$GitArgs)
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        & git @GitArgs *> $null
        return $LASTEXITCODE
    } finally {
        $ErrorActionPreference = $previous
    }
}

function Invoke-Git {
    param([Parameter(Mandatory = $true)][string[]]$GitArgs)
    $output = & git @GitArgs
    if ($LASTEXITCODE -ne 0) {
        throw "git $($GitArgs -join ' ') failed with exit code $LASTEXITCODE"
    }
    return $output
}

function Read-InputLine {
    param(
        [Parameter(Mandatory = $true)][string]$Prompt,
        [string]$Default = ''
    )
    if ($Default -ne '') {
        Write-Host -NoNewline ("{0} [{1}]: " -f $Prompt, $Default)
    } else {
        Write-Host -NoNewline ("{0}: " -f $Prompt)
    }
    $line = [Console]::ReadLine()
    if ($null -eq $line) {
        throw "no input available for prompt '$Prompt' (interactive mode requires a terminal or piped input)"
    }
    $line = $line.Trim()
    if ($line -eq '') {
        return $Default
    }
    return $line
}

function Read-YesNo {
    param(
        [Parameter(Mandatory = $true)][string]$Prompt,
        [bool]$Default = $false
    )
    $hint = if ($Default) { 'Y/n' } else { 'y/N' }
    while ($true) {
        Write-Host -NoNewline ("{0} [{1}]: " -f $Prompt, $hint)
        $line = [Console]::ReadLine()
        if ($null -eq $line) {
            throw "no input available for prompt '$Prompt' (interactive mode requires a terminal or piped input)"
        }
        $line = $line.Trim().ToLowerInvariant()
        if ($line -eq '') {
            return $Default
        }
        if ($line -eq 'y' -or $line -eq 'yes') {
            return $true
        }
        if ($line -eq 'n' -or $line -eq 'no') {
            return $false
        }
        Write-Host 'Please answer y or n.'
    }
}

function Select-BranchInteractive {
    param([string]$DefaultBranch = '')

    $current = ''
    $currentOutput = & git rev-parse --abbrev-ref HEAD 2>$null
    if ($LASTEXITCODE -eq 0 -and $currentOutput) {
        $current = ($currentOutput | Select-Object -First 1).Trim()
    }

    $localBranches = @(Invoke-Git @('for-each-ref', '--format=%(refname:short)', 'refs/heads') |
        ForEach-Object { $_.Trim() } | Where-Object { $_ })
    $remoteBranches = @(Invoke-Git @('for-each-ref', '--format=%(refname:short)', "refs/remotes/$Remote") |
        ForEach-Object { $_.Trim() } | Where-Object { $_ -and $_ -notmatch '/HEAD$' })

    $choices = New-Object System.Collections.Generic.List[object]
    $seen = @{}
    foreach ($name in $localBranches) {
        $label = if ($name -eq $current) { "$name (current)" } else { $name }
        $choices.Add([pscustomobject]@{ Name = $name; Label = $label })
        $seen[$name] = $true
    }
    foreach ($ref in $remoteBranches) {
        $name = $ref
        if ($ref.StartsWith("$Remote/")) {
            $name = $ref.Substring($Remote.Length + 1)
        }
        if ($seen.ContainsKey($name)) {
            continue
        }
        $choices.Add([pscustomobject]@{ Name = $name; Label = $ref })
        $seen[$name] = $true
    }

    if ($choices.Count -eq 0) {
        throw 'no branches found; does this repository have any commits?'
    }

    Write-Host 'Branches:'
    for ($i = 0; $i -lt $choices.Count; $i++) {
        Write-Host ("  {0}) {1}" -f ($i + 1), $choices[$i].Label)
    }

    $default = $DefaultBranch
    if (-not $default -or -not $seen.ContainsKey($default)) {
        $default = $choices[0].Name
    }

    while ($true) {
        $answer = Read-InputLine -Prompt 'Select branch (number or name)' -Default $default
        $index = 0
        if ($answer -match '^\d+$' -and [int]::TryParse($answer, [ref]$index)) {
            $index -= 1
            if ($index -ge 0 -and $index -lt $choices.Count) {
                return $choices[$index].Name
            }
            Write-Host 'Invalid branch number.'
            continue
        }
        $candidate = $answer
        if ($candidate.StartsWith("$Remote/")) {
            $candidate = $candidate.Substring($Remote.Length + 1)
        }
        if ($seen.ContainsKey($candidate)) {
            return $candidate
        }
        Write-Host "Unknown branch '$answer'."
    }
}

function Select-ModeInteractive {
    param([string]$DefaultMode = 'revert')

    Write-Host 'Mode:'
    Write-Host '  1) revert - create one revert commit (safe for shared branches)'
    Write-Host '  2) reset  - drop the commits and force-push (rewrites history)'
    $default = if ($DefaultMode -eq 'reset') { '2' } else { '1' }
    while ($true) {
        $answer = (Read-InputLine -Prompt 'Select mode' -Default $default).ToLowerInvariant()
        if ($answer -eq '1' -or $answer -eq 'revert') {
            return 'revert'
        }
        if ($answer -eq '2' -or $answer -eq 'reset') {
            return 'reset'
        }
        Write-Host 'Please enter 1 for revert or 2 for reset.'
    }
}

function Select-CountInteractive {
    param([int]$DefaultCount = 0)

    $total = [int]((Invoke-Git @('rev-list', '--count', 'HEAD') | Select-Object -First 1).Trim())
    $max = $total - 1
    if ($max -lt 1) {
        throw "cannot go back any commits: branch has $total commit(s) (need at least 2)"
    }
    Write-Host 'Recent commits:'
    Invoke-Git @('log', '--oneline', '-10') | ForEach-Object { Write-Host "  $_" }
    $default = 1
    if ($DefaultCount -ge 1 -and $DefaultCount -le $max) {
        $default = $DefaultCount
    }
    while ($true) {
        $answer = Read-InputLine -Prompt "How many commits to go back from the tip? (1-$max)" -Default "$default"
        $value = 0
        if ([int]::TryParse($answer, [ref]$value) -and $value -ge 1 -and $value -le $max) {
            return $value
        }
        Write-Host "Please enter a whole number between 1 and $max."
    }
}

$countProvided = $PSBoundParameters.ContainsKey('Count')
if ($countProvided -and $Count -lt 1) {
    throw 'Count must be at least 1'
}

$pushEnabled = $Push.IsPresent
$dryRunEnabled = $DryRun.IsPresent
$confirmResetEnabled = $ConfirmReset.IsPresent
$hasConsole = (-not [Console]::IsInputRedirected) -and (-not [Console]::IsOutputRedirected)
$interactiveMode = $Interactive.IsPresent -or ((-not $countProvided) -and $hasConsole -and [string]::IsNullOrEmpty($env:CI))

if ((Invoke-GitExitCode @('rev-parse', '--is-inside-work-tree')) -ne 0) {
    throw 'not inside a git repository'
}

$repoRoot = (Invoke-Git @('rev-parse', '--show-toplevel') | Select-Object -First 1).Trim()
Push-Location -LiteralPath $repoRoot
try {
    if (-not $interactiveMode) {
        if (-not $dryRunEnabled) {
            $dirty = Invoke-Git @('status', '--porcelain')
            if ($dirty) {
                throw 'working tree has uncommitted changes; commit or stash them first'
            }
        }
        if ($Mode -eq 'reset' -and -not $confirmResetEnabled -and -not $dryRunEnabled) {
            throw 'reset mode drops commits and rewrites history; pass -ConfirmReset to proceed'
        }
    }

    if ($interactiveMode) {
        $Branch = Select-BranchInteractive -DefaultBranch $Branch
    }

    if ($Branch) {
        $current = (Invoke-Git @('rev-parse', '--abbrev-ref', 'HEAD') | Select-Object -First 1).Trim()
        if ($current -ne $Branch) {
            if ((Invoke-GitExitCode @('show-ref', '--verify', '--quiet', "refs/heads/$Branch")) -eq 0) {
                Invoke-Git @('checkout', $Branch) | Out-Null
            } elseif ((Invoke-GitExitCode @('show-ref', '--verify', '--quiet', "refs/remotes/$Remote/$Branch")) -eq 0) {
                Invoke-Git @('checkout', '-B', $Branch, "$Remote/$Branch") | Out-Null
            } else {
                Invoke-Git @('fetch', $Remote, $Branch) | Out-Null
                Invoke-Git @('checkout', '-B', $Branch, 'FETCH_HEAD') | Out-Null
            }
        }
    }

    $targetBranch = $Branch
    if (-not $targetBranch) {
        $targetBranch = (Invoke-Git @('rev-parse', '--abbrev-ref', 'HEAD') | Select-Object -First 1).Trim()
        if ($targetBranch -eq 'HEAD') {
            throw 'detached HEAD; pass -Branch to select the branch to operate on'
        }
    }

    if ($interactiveMode) {
        $Count = Select-CountInteractive -DefaultCount $Count
        $Mode = Select-ModeInteractive -DefaultMode $Mode
        $pushEnabled = Read-YesNo -Prompt "Push to $Remote/${targetBranch}?" -Default $pushEnabled
        $dryRunEnabled = Read-YesNo -Prompt 'Dry run only (preview, no changes)?' -Default $dryRunEnabled
        if ($Mode -eq 'reset' -and -not $confirmResetEnabled -and -not $dryRunEnabled) {
            while ($true) {
                $answer = Read-InputLine -Prompt "Type 'reset' to confirm destructive history rewrite (or 'no' to cancel)" -Default ''
                if ($answer -eq 'reset') {
                    $confirmResetEnabled = $true
                    break
                }
                if ($answer -eq '' -or $answer -eq 'no' -or $answer -eq 'n' -or $answer -eq 'N') {
                    throw 'aborted, no changes made'
                }
                Write-Host "Please type 'reset' to confirm or 'no' to cancel."
            }
        }
        if (-not $dryRunEnabled) {
            $dirty = Invoke-Git @('status', '--porcelain')
            if ($dirty) {
                throw 'working tree has uncommitted changes; commit or stash them first'
            }
        }
    }

    if ($Count -lt 1) {
        throw 'Count is required (use -Count or run interactively with no arguments)'
    }
    if ($Mode -eq 'reset' -and -not $confirmResetEnabled -and -not $dryRunEnabled) {
        throw 'reset mode drops commits and rewrites history; pass -ConfirmReset to proceed'
    }

    if ((Invoke-GitExitCode @('rev-parse', '--verify', '--quiet', "HEAD~$Count^{commit}")) -ne 0) {
        $total = [int]((Invoke-Git @('rev-list', '--count', 'HEAD') | Select-Object -First 1).Trim())
        throw "cannot go back $Count commit(s): branch has $total commit(s) (need at least $($Count + 1))"
    }
    $baseSha = (Invoke-Git @('rev-parse', "HEAD~$Count^{commit}") | Select-Object -First 1).Trim()

    if ($Mode -eq 'revert') {
        $merges = [int]((Invoke-Git @('rev-list', '--count', '--merges', "$baseSha..HEAD") | Select-Object -First 1).Trim())
        if ($merges -gt 0) {
            throw "cannot revert: the last $Count commit(s) include $merges merge commit(s); revert them manually or use -Mode reset"
        }
    }

    if ($dryRunEnabled) {
        Write-Host 'dry run: no changes made'
        Write-Host "branch: $targetBranch"
        if ($Mode -eq 'revert') {
            Write-Host "would revert the last $Count commit(s) with one revert commit:"
        } else {
            Write-Host "would reset $targetBranch to $baseSha and drop the last $Count commit(s):"
        }
        Invoke-Git @('log', '--oneline', "$baseSha..HEAD") | ForEach-Object { Write-Host "  $_" }
        if ($pushEnabled) {
            Write-Host "would push to $Remote/$targetBranch"
        }
        return
    }

    if ($interactiveMode) {
        Write-Host 'Plan:'
        Write-Host "  branch: $targetBranch"
        if ($Mode -eq 'revert') {
            Write-Host "  action: revert the last $Count commit(s) with one revert commit"
        } else {
            Write-Host "  action: reset $targetBranch to $baseSha and drop the last $Count commit(s)"
        }
        Write-Host '  commits:'
        Invoke-Git @('log', '--oneline', "$baseSha..HEAD") | ForEach-Object { Write-Host "    $_" }
        if ($pushEnabled) {
            Write-Host "  push: yes ($Remote/$targetBranch)"
        } else {
            Write-Host '  push: no'
        }
        if (-not (Read-YesNo -Prompt 'Proceed?' -Default $false)) {
            throw 'aborted, no changes made'
        }
    }

    $origSha = (Invoke-Git @('rev-parse', 'HEAD') | Select-Object -First 1).Trim()

    if ($Mode -eq 'revert') {
        & git revert --no-commit "$baseSha..HEAD"
        if ($LASTEXITCODE -ne 0) {
            Invoke-GitExitCode @('revert', '--abort') | Out-Null
            throw 'git revert failed (conflict?); aborted, no changes made'
        }

        & git diff --cached --quiet
        if ($LASTEXITCODE -eq 0) {
            Invoke-GitExitCode @('revert', '--abort') | Out-Null
            throw "reverting the last $Count commit(s) produces no changes; nothing to commit"
        }

        if ($Count -eq 1) {
            $originalSubject = (Invoke-Git @('log', '-1', '--format=%s', 'HEAD') | Select-Object -First 1).Trim()
            $subject = 'Revert "{0}"' -f $originalSubject
        } else {
            $subject = "Revert last $Count commits"
        }
        $bodyLines = Invoke-Git @('log', '--format=- %h %s', "$baseSha..HEAD")
        $message = $subject + "`n`nThis reverts the following commits:`n" + ($bodyLines -join "`n") + "`n"

        $messageFile = [System.IO.Path]::GetTempFileName()
        try {
            $utf8NoBom = New-Object System.Text.UTF8Encoding($false)
            [System.IO.File]::WriteAllText($messageFile, $message, $utf8NoBom)
            Invoke-Git @('commit', '-F', $messageFile) | Out-Null
        } finally {
            Remove-Item -LiteralPath $messageFile -Force -ErrorAction SilentlyContinue
        }
    } else {
        Invoke-Git @('reset', '--hard', $baseSha) | Out-Null
    }

    if ($pushEnabled) {
        if ($Mode -eq 'reset') {
            $lsRc = Invoke-GitExitCode @('ls-remote', '--exit-code', '--heads', $Remote, $targetBranch)
            if ($lsRc -eq 0) {
                $lease = '--force-with-lease=refs/heads/{0}:{1}' -f $targetBranch, $origSha
                Invoke-Git @('push', $lease, $Remote, "HEAD:refs/heads/$targetBranch") | Out-Null
            } elseif ($lsRc -eq 2) {
                Invoke-Git @('push', $Remote, "HEAD:refs/heads/$targetBranch") | Out-Null
            } else {
                throw "could not inspect ${Remote}/${targetBranch} (git ls-remote exit code $lsRc)"
            }
        } else {
            Invoke-Git @('push', $Remote, "HEAD:refs/heads/$targetBranch") | Out-Null
        }
    } else {
        Write-Host "not pushing (pass -Push to update $Remote/$targetBranch)"
    }
} finally {
    Pop-Location
}
