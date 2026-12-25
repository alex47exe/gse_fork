@echo off
setlocal

set "PS_SCRIPT=%~dp0revert-commits.ps1"

if /i "%~1"=="--help" goto :help
if /i "%~1"=="-h" goto :help
if /i "%~1"=="/?" goto :help

if not exist "%PS_SCRIPT%" (
  1>&2 echo:error: PowerShell script not found: "%PS_SCRIPT%"
  exit /b 1
)

set "PS_EXE="
where pwsh.exe >nul 2>&1 && set "PS_EXE=pwsh.exe"
if not defined PS_EXE (
  where powershell.exe >nul 2>&1 && set "PS_EXE=powershell.exe"
)
if not defined PS_EXE (
  1>&2 echo:error: PowerShell not found. Install PowerShell 7+ or use Windows PowerShell.
  exit /b 1
)

"%PS_EXE%" -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%PS_SCRIPT%" %*
exit /b %ERRORLEVEL%

:help
echo Revert or remove the last N commits on a branch.
echo:
echo Usage: %~nx0 [options]
echo:
echo Run with no arguments in a terminal for guided interactive prompts, or pass
echo options through to revert-commits.ps1, for example:
echo:
echo   %~nx0
echo   %~nx0 -Count 2 -Branch dev -DryRun
echo   %~nx0 -Count 1 -Branch dev -Mode reset -ConfirmReset -Push
echo:
echo Options: -Count, -Mode, -Branch, -Remote, -Push, -DryRun, -ConfirmReset, -Interactive.
echo Run "Get-Help %~dp0revert-commits.ps1 -Full" for details.
exit /b 0
