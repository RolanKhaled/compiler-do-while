@echo off
setlocal enabledelayedexpansion

echo Checking for C++ compiler...

REM Try to add MinGW to PATH if it exists locally
if exist "C:\mingw64\bin\g++.exe" (
    set PATH=C:\mingw64\bin;!PATH!
)

REM Check for g++
g++ --version >nul 2>&1
if !errorlevel! equ 0 (
    echo Found g++. Compiling...
    g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
    if !errorlevel! neq 0 (
        echo Compilation failed.
        goto :end
    )
    g++ -std=c++17 gui.cpp -o compiler_gui.exe
    if !errorlevel! equ 0 (
        echo GUI compilation successful.
    ) else (
        echo GUI compilation failed.
    )
    echo Compilation successful. Run compiler.exe or compiler_gui.exe to test.
    goto :end
)

REM Check for MSVC cl
cl.exe >nul 2>&1
if !errorlevel! equ 0 (
    echo Found cl ^(MSVC^). Compiling...
    cl /std:c++17 /EHsc main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp /Fe:compiler.exe
    if !errorlevel! equ 0 (
        echo Compilation successful. Run compiler.exe to test.
    ) else (
        echo Compilation failed.
    )
    goto :end
)

REM Check for clang++
clang++ --version >nul 2>&1
if !errorlevel! equ 0 (
    echo Found clang++. Compiling...
    clang++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
    if !errorlevel! neq 0 (
        echo Compilation failed.
        goto :end
    )
    clang++ -std=c++17 gui.cpp -o compiler_gui.exe
    if !errorlevel! equ 0 (
        echo GUI compilation successful.
    ) else (
        echo GUI compilation failed.
    )
    echo Compilation successful. Run compiler.exe or compiler_gui.exe to test.
    goto :end
)

echo No C++ compiler found.
echo Please:
echo 1. Download MinGW from https://winlibs.com/
echo 2. Extract to C:\mingw64
echo 3. Run setup_mingw.bat to add to PATH
echo 4. Close VSCode and reopen it
echo 5. Try building again

:end
endlocal
