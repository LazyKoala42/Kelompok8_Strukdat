@echo off
setlocal
cd /d "%~dp0"

rem ==========================================================================
rem  BUILD KAMUS TO THE MOON (Windows + MSYS2 UCRT64)
rem  Lokasi MSYS2 dicari otomatis. Jika MSYS2 ada di lokasi lain, jalankan:
rem     set MSYS_UCRT=F:\lokasi\msys64\ucrt64   (cmd)
rem     $env:MSYS_UCRT="F:\lokasi\msys64\ucrt64" (PowerShell)
rem  lalu jalankan build.bat lagi.
rem ==========================================================================
if not defined MSYS_UCRT (
    for %%P in (C:\msys64 D:\msys64 E:\msys64 C:\msys2 D:\msys2 E:\msys2) do (
        if not defined MSYS_UCRT if exist "%%P\ucrt64\include\SDL2\SDL.h" set MSYS_UCRT=%%P\ucrt64
    )
)
if not defined MSYS_UCRT (
    echo MSYS2 UCRT64 + SDL2 tidak ditemukan!
    echo Install MSYS2, lalu jalankan di terminal "MSYS2 UCRT64":
    echo   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2
    exit /b 1
)
echo Memakai MSYS2 di: %MSYS_UCRT%

set PATH=%MSYS_UCRT%\bin;%PATH%
set GPP=%MSYS_UCRT%\bin\g++.exe
set INC_SDL=%MSYS_UCRT%\include\SDL2
set LIB_SDL=%MSYS_UCRT%\lib

if not exist bin mkdir bin

echo Compiling Kelompok 8 - To The Moon...
"%GPP%" -std=c++17 -Wall -Wextra -O2 ^
    -Iinclude -Ilibs -Ilibs\imgui -I"%INC_SDL%" ^
    src\main.cpp ^
    libs\imgui\imgui.cpp ^
    libs\imgui\imgui_draw.cpp ^
    libs\imgui\imgui_tables.cpp ^
    libs\imgui\imgui_widgets.cpp ^
    libs\imgui\imgui_impl_sdl2.cpp ^
    libs\imgui\imgui_impl_sdlrenderer2.cpp ^
    -L"%LIB_SDL%" -static-libgcc -static-libstdc++ -lmingw32 -lSDL2main -lSDL2 ^
    -o bin\kamus_app.exe

if %errorlevel% neq 0 (
    echo Build GAGAL!
    exit /b %errorlevel%
)

rem Salin DLL yang dibutuhkan (SDL3.dll diperlukan jika SDL2 berupa sdl2-compat)
for %%D in (SDL2.dll SDL3.dll libwinpthread-1.dll) do (
    if exist "%MSYS_UCRT%\bin\%%D" copy /Y "%MSYS_UCRT%\bin\%%D" bin\ >nul
)

echo Build SUKSES! Jalankan dari folder proyek dengan: bin\kamus_app.exe
