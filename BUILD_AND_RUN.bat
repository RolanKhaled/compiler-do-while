@echo off
REM ============================================
REM Do-While Compiler Build and Run Script
REM ============================================

setlocal enabledelayedexpansion

REM Check if g++ is available
where g++ >nul 2>&1
if errorlevel 1 (
    REM Try adding MinGW to path
    if exist "C:\mingw64\bin\g++.exe" (
        set "PATH=C:\mingw64\bin;%PATH%"
    ) else (
        echo.
        echo ERROR: g++ not found!
        echo.
        echo Please install MinGW from: https://winlibs.com/
        echo Extract to: C:\mingw64
        echo.
        echo Or install using Chocolatey:
        echo   choco install mingw
        echo.
        pause
        exit /b 1
    )
)

cd /d "%~dp0"

echo.
echo ============================================
echo Do-While Compiler - Build and Run
echo ============================================
echo.

REM Build compiler
echo [1/3] Building compiler.exe...
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe 2>build_err.txt
if errorlevel 1 (
    echo ERROR: Compiler build failed!
    type build_err.txt
    pause
    exit /b 1
)
echo ✓ compiler.exe ready
del build_err.txt

REM Build GUI
echo [2/3] Building gui_enhanced.exe...
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32 2>build_err.txt
if errorlevel 1 (
    echo ERROR: GUI build failed!
    type build_err.txt
    pause
    exit /b 1
)
echo ✓ gui_enhanced.exe ready
del build_err.txt

echo.
echo ============================================
echo Build successful! Launching GUI...
echo ============================================
echo.

REM Launch GUI
start "" gui_enhanced.exe

echo GUI launched in background.
echo.
pause

endlocal
