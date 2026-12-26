@echo off
setlocal
if "%~1"=="" (
    powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0overlay_switcher.ps1" -Interactive
) else (
    powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0overlay_switcher.ps1" %*
)
set "RC=%ERRORLEVEL%"
if "%~1"=="" pause
exit /b %RC%
