@echo off
setlocal enabledelayedexpansion

REM Add MinGW to path if it exists
if exist "C:\mingw64\bin\g++.exe" (
    set "PATH=C:\mingw64\bin;%PATH%"
)

REM Build the compiler
echo Building compiler.exe...
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
if errorlevel 1 (
    echo Compiler build failed!
    pause
    exit /b 1
)
echo OK - compiler.exe built

REM Build the enhanced GUI
echo Building gui_enhanced.exe...
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32
if errorlevel 1 (
    echo GUI build failed!
    pause
    exit /b 1
)
echo OK - gui_enhanced.exe built

REM Run the GUI
echo.
echo Launching gui_enhanced.exe...
start gui_enhanced.exe

endlocal
