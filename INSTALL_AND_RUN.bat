@echo off
setlocal enabledelayedexpansion

echo.
echo ========================================
echo Compiler Setup and GUI Launcher
echo ========================================
echo.

REM Try common MinGW paths
set "compilerFound=0"

echo Searching for C++ compilers...
echo.

REM Check MinGW64
if exist "C:\mingw64\bin\g++.exe" (
    echo [FOUND] MinGW64 at C:\mingw64
    set "PATH=C:\mingw64\bin;!PATH!"
    set "compilerFound=1"
    goto :build
)

REM Check MinGW32
if exist "C:\mingw32\bin\g++.exe" (
    echo [FOUND] MinGW32 at C:\mingw32
    set "PATH=C:\mingw32\bin;!PATH!"
    set "compilerFound=1"
    goto :build
)

REM Check system PATH for g++
where g++ >nul 2>&1
if !errorlevel! equ 0 (
    echo [FOUND] g++ in system PATH
    set "compilerFound=1"
    goto :build
)

REM Check for clang++
where clang++ >nul 2>&1
if !errorlevel! equ 0 (
    echo [FOUND] clang++ in system PATH
    set "compilerFound=1"
    goto :build
)

REM Check for MSVC
where cl.exe >nul 2>&1
if !errorlevel! equ 0 (
    echo [FOUND] MSVC (cl.exe) in system PATH
    set "compilerFound=1"
    goto :build
)

REM No compiler found
if !compilerFound! equ 0 (
    echo.
    echo ========================================
    echo ERROR: No C++ compiler found!
    echo ========================================
    echo.
    echo You need to install a C++ compiler.
    echo.
    echo OPTION 1: MinGW (Recommended)
    echo   1. Download from: https://winlibs.com/
    echo   2. Extract to: C:\mingw64
    echo   3. Run this script again
    echo.
    echo OPTION 2: Visual Studio (MSVC)
    echo   1. Download: Visual Studio Community
    echo   2. Install with C++ workload
    echo   3. Run this script again
    echo.
    echo OPTION 3: Clang++
    echo   1. Download from: https://releases.llvm.org/
    echo   2. Install and add to system PATH
    echo   3. Run this script again
    echo.
    pause
    exit /b 1
)

:build
cd /d "c:\Users\rolan\OneDrive\Desktop\compiler_project"

echo.
echo ========================================
echo Building Compiler and GUI
echo ========================================
echo.

echo [1/3] Building compiler.exe...
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe 2>nul
if !errorlevel! equ 0 (
    echo [OK] compiler.exe built
) else (
    echo [FAILED] compiler.exe build failed
    pause
    exit /b 1
)

echo [2/3] Building gui_enhanced.exe...
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32 2>nul
if !errorlevel! equ 0 (
    echo [OK] gui_enhanced.exe built
) else (
    echo [FAILED] gui_enhanced.exe build failed
    pause
    exit /b 1
)

echo [3/3] Launching GUI...
echo.

start "" gui_enhanced.exe

echo [OK] GUI launched!
echo.
echo ========================================
echo GUI is now running in a separate window
echo ========================================
echo.

endlocal
