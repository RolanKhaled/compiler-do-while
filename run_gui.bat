@echo off
REM Do-While Compiler Python GUI Launcher

cd /d "c:\Users\rolan\OneDrive\Desktop\compiler_project"

echo.
echo ========================================
echo Do-While Compiler GUI (Python)
echo ========================================
echo.

REM Check if Python is installed
python --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: Python is not installed or not in PATH
    echo.
    echo Download Python from: https://www.python.org/downloads/
    echo When installing, make sure to check "Add Python to PATH"
    echo.
    pause
    exit /b 1
)

echo Starting GUI...
python gui.py

if errorlevel 1 (
    echo.
    echo ERROR: GUI failed to start
    echo.
    pause
    exit /b 1
)

endlocal
