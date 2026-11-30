@echo off
rem Jalankan aplikasi dari root proyek agar folder data\ dan assets\ terbaca
cd /d "%~dp0"
if not exist bin\kamus_app.exe (
    call build.bat
    if errorlevel 1 exit /b 1
)
start "" bin\kamus_app.exe
