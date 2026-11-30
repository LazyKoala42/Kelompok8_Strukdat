@echo off
setlocal
set PATH=C:\msys64\ucrt64\bin;%PATH%
set GPP=C:\msys64\ucrt64\bin\g++.exe
set INC_SDL=C:\msys64\ucrt64\include\SDL2
set LIB_SDL=C:\msys64\ucrt64\lib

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

if exist C:\msys64\ucrt64\bin\SDL2.dll (
    copy /Y C:\msys64\ucrt64\bin\SDL2.dll bin\SDL2.dll >nul
)
if exist C:\msys64\ucrt64\bin\libwinpthread-1.dll (
    copy /Y C:\msys64\ucrt64\bin\libwinpthread-1.dll bin\libwinpthread-1.dll >nul
)

echo Build SUKSES! Jalankan dengan: bin\kamus_app.exe
