@echo off
setlocal enabledelayedexpansion

set SFML_PATH=E:\Dossier_Bryan\tools\frameworks\c++\sfml\SFML-2.5.1
set BUILD=build

:: Create build folder if it doesn't exist
if not exist %BUILD% mkdir %BUILD%

:: -----------------------------------------------
:: STEP 1: Compile ImGui only if not already done
:: -----------------------------------------------
if not exist %BUILD%\imgui_precompiled.o (
    echo Compiling ImGui ^(one time only^)...
    g++ -std=c++17 -O2 -c ^
        imgui/imgui.cpp ^
        imgui/imgui_draw.cpp ^
        imgui/imgui_tables.cpp ^
        imgui/imgui_widgets.cpp ^
        imgui/imgui-SFML.cpp ^
        -I./imgui ^
        -I"%SFML_PATH%\include" ^
        -w

    echo Linking ImGui objects...
    ld -r imgui.o imgui_draw.o imgui_tables.o imgui_widgets.o imgui-SFML.o ^
        -o %BUILD%\imgui_precompiled.o

    :: Move intermediate .o files into build too
    move imgui.o %BUILD%\ >nul
    move imgui_draw.o %BUILD%\ >nul
    move imgui_tables.o %BUILD%\ >nul
    move imgui_widgets.o %BUILD%\ >nul
    move imgui-SFML.o %BUILD%\ >nul

    echo ImGui ready.
) else (
    echo ImGui already compiled, skipping.
)

:: -----------------------------------------------
:: STEP 2: Compile only YOUR game files
:: -----------------------------------------------
echo Compiling game...
set FILES=
for /R src %%f in (*.cpp) do (
    set FILES=!FILES! "%%f"
)

g++ -std=c++17 -O2 !FILES! %BUILD%\imgui_precompiled.o ^
-o %BUILD%\avion.exe ^
-I. ^
-I./imgui ^
-Iinclude ^
-I"%SFML_PATH%\include" ^
-L"%SFML_PATH%\lib" ^
-lsfml-graphics -lsfml-window -lsfml-system -lopengl32 -w

if %errorlevel% neq 0 (
    echo Compilation failed!
    pause
    exit /b %errorlevel%
)

echo Running game...
%BUILD%\avion.exe
pause