@echo off
REM Add MinGW to the system PATH permanently

setlocal enabledelayedexpansion

REM Set your MinGW installation path here
set MINGW_PATH=C:\mingw64

REM Check if the path exists
if not exist "%MINGW_PATH%\bin\g++.exe" (
    echo.
    echo Error: MinGW not found at %MINGW_PATH%
    echo.
    echo Please edit this script and set MINGW_PATH to your MinGW installation directory.
    echo.
    echo For example: set MINGW_PATH=C:\mingw64
    echo.
    pause
    exit /b 1
)

echo Adding %MINGW_PATH%\bin to system PATH...

REM Add to PATH for current session
set PATH=%MINGW_PATH%\bin;%PATH%

REM Test if g++ works
g++ --version >nul 2>&1
if !errorlevel! equ 0 (
    echo Success! g++ is now available.
    echo.
    echo Testing g++ version:
    g++ --version
    echo.
    echo You can now build the project using: build_simple.bat
) else (
    echo Error: g++ not found!
    pause
    exit /b 1
)

endlocal
