@echo off
setlocal enabledelayedexpansion

echo Building Do-While Compiler with Enhanced GUI...
echo.

REM Try to add MinGW to PATH if it exists locally
if exist "C:\mingw64\bin\g++.exe" (
    set PATH=C:\mingw64\bin;!PATH!
)

REM Check for g++
g++ --version >nul 2>&1
if !errorlevel! equ 0 (
    echo Found g++. Compiling...
    echo.
    
    echo [1/2] Building compiler.exe...
    g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
    if !errorlevel! equ 0 (
        echo [OK] compiler.exe built successfully
    ) else (
        echo [FAILED] Compiler build failed
        goto :end
    )
    
    echo.
    echo [2/2] Building gui_enhanced.exe...
    g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32
    if !errorlevel! equ 0 (
        echo [OK] gui_enhanced.exe built successfully
    ) else (
        echo [FAILED] GUI build failed
        goto :end
    )
    
    echo.
    echo ========================================
    echo Build complete! 
    echo Run: gui_enhanced.exe
    echo ========================================
    goto :end
)

REM Check for clang++
clang++ --version >nul 2>&1
if !errorlevel! equ 0 (
    echo Found clang++. Compiling...
    clang++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
    if !errorlevel! equ 0 (
        clang++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32
        if !errorlevel! equ 0 (
            echo Build successful! Run gui_enhanced.exe
        )
    )
    goto :end
)

echo No C++ compiler found. Install MinGW or Visual Studio.

:end
endlocal
