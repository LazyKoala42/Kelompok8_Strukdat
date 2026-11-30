@echo off
setlocal
cd /d "%~dp0"

rem Compile & jalankan unit test CustomHashMap (tidak membuka jendela GUI)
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
"%MSYS_UCRT%\bin\g++.exe" -std=c++17 -Wall -Wextra -O1 -static ^
    -Iinclude -Ilibs -Ilibs\imgui -I"%MSYS_UCRT%\include\SDL2" ^
    tests\test_hashmap.cpp -o bin\test_hashmap.exe
if %errorlevel% neq 0 (
    echo Compile unit test GAGAL!
    exit /b %errorlevel%
)
bin\test_hashmap.exe
