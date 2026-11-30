@echo off
setlocal
cd /d "%~dp0"

rem Compile benchmark & kamus versi CLI (tanpa jendela GUI)
rem   tools.bat            -> compile keduanya lalu jalankan benchmark
rem   bin\cli_kamus.exe    -> jalankan kamus versi terminal (dari root proyek)
if not defined MSYS_UCRT (
    for %%P in (C:\msys64 D:\msys64 E:\msys64 C:\msys2 D:\msys2 E:\msys2) do (
        if not defined MSYS_UCRT if exist "%%P\ucrt64\include\SDL2\SDL.h" set MSYS_UCRT=%%P\ucrt64
    )
)
if not defined MSYS_UCRT (
    echo MSYS2 UCRT64 + SDL2 tidak ditemukan! Lihat petunjuk di build.bat
    exit /b 1
)

if not exist bin mkdir bin
set FLAGS=-std=c++17 -Wall -Wextra -O2 -static -Iinclude -Ilibs -Ilibs\imgui -I"%MSYS_UCRT%\include\SDL2"

echo Compiling benchmark_hashmap...
"%MSYS_UCRT%\bin\g++.exe" %FLAGS% tests\benchmark_hashmap.cpp -o bin\benchmark_hashmap.exe
if %errorlevel% neq 0 exit /b %errorlevel%

echo Compiling cli_kamus...
"%MSYS_UCRT%\bin\g++.exe" %FLAGS% tools\cli_kamus.cpp -o bin\cli_kamus.exe
if %errorlevel% neq 0 exit /b %errorlevel%

echo.
bin\benchmark_hashmap.exe
echo.
echo Kamus versi terminal: bin\cli_kamus.exe
