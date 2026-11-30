@echo off
cd /d "%~dp0"
if not exist bin\kamus_app.exe (
    call build.bat
    if %errorlevel% neq 0 exit /b %errorlevel%
)
start "" "%~dp0bin\kamus_app.exe"
