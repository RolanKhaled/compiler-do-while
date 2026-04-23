# MinGW Setup and Compiler Installation Guide

# Check for available C++ compilers
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Checking for C++ Compilers..." -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$compilerFound = $false

# Check for clang++
Write-Host "Checking for clang++..." -ForegroundColor Yellow
try {
    $version = & clang++ --version 2>$null
    if ($LASTEXITCODE -eq 0) {
        Write-Host "✓ Found clang++" -ForegroundColor Green
        Write-Host "  Version: $($version[0])" -ForegroundColor Green
        $compilerFound = $true
        $compiler = "clang++"
    }
} catch {}

# Check for MSVC (cl.exe)
if (-not $compilerFound) {
    Write-Host "Checking for MSVC (cl.exe)..." -ForegroundColor Yellow
    try {
        $version = & cl.exe 2>&1 | Select-Object -First 1
        if ($LASTEXITCODE -eq 0 -or $LASTEXITCODE -eq 1) {
            Write-Host "✓ Found MSVC" -ForegroundColor Green
            Write-Host "  Version: $version" -ForegroundColor Green
            $compilerFound = $true
            $compiler = "cl.exe"
        }
    } catch {}
}

# Check for g++ in common locations
if (-not $compilerFound) {
    Write-Host "Checking for g++ (MinGW)..." -ForegroundColor Yellow
    $mingwPaths = @(
        "C:\mingw64\bin\g++.exe",
        "C:\mingw32\bin\g++.exe",
        "C:\Program Files\mingw-w64\x86_64-w64-mingw32\bin\g++.exe"
    )
    
    foreach ($path in $mingwPaths) {
        if (Test-Path $path) {
            Write-Host "✓ Found g++ at: $path" -ForegroundColor Green
            $compilerFound = $true
            $compiler = $path
            break
        }
    }
}

Write-Host ""

if (-not $compilerFound) {
    Write-Host "❌ NO C++ COMPILER FOUND!" -ForegroundColor Red
    Write-Host ""
    Write-Host "You need to install a C++ compiler. Choose one:" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Option 1: MinGW (Easiest for beginners)" -ForegroundColor Cyan
    Write-Host "  1. Visit: https://winlibs.com/" -ForegroundColor White
    Write-Host "  2. Download: latest 'posix' version" -ForegroundColor White
    Write-Host "  3. Extract to: C:\mingw64" -ForegroundColor White
    Write-Host "  4. Add to PATH or use setup script" -ForegroundColor White
    Write-Host ""
    Write-Host "Option 2: Visual Studio (MSVC)" -ForegroundColor Cyan
    Write-Host "  1. Download: Visual Studio Community" -ForegroundColor White
    Write-Host "  2. Install with C++ workload" -ForegroundColor White
    Write-Host ""
    Write-Host "Option 3: Clang++" -ForegroundColor Cyan
    Write-Host "  1. Download from: https://releases.llvm.org/" -ForegroundColor White
    Write-Host "  2. Install and add to PATH" -ForegroundColor White
    Write-Host ""
    pause
    exit 1
}

# If g++ not in PATH but found, add it
if ($compiler -ne "g++" -and $compiler -ne "clang++" -and $compiler -ne "cl.exe") {
    Write-Host "Adding MinGW to PATH..." -ForegroundColor Yellow
    $mingwBinPath = Split-Path $compiler
    $env:PATH = "$mingwBinPath;$env:PATH"
    Write-Host "✓ MinGW added to PATH" -ForegroundColor Green
}

# Now build
$projectPath = "c:\Users\rolan\OneDrive\Desktop\compiler_project"
Set-Location $projectPath

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Building Compiler and GUI" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

Write-Host "[1/3] Building compiler.exe with $compiler..." -ForegroundColor Yellow

if ($compiler -eq "cl.exe") {
    # MSVC build
    & cl.exe /std:c++latest /EHsc main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp /Fe:compiler.exe 2>&1
} else {
    # g++ or clang++ build
    & $compiler -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe 2>&1
}

if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ compiler.exe built successfully" -ForegroundColor Green
} else {
    Write-Host "✗ Compiler build failed!" -ForegroundColor Red
    pause
    exit 1
}

Write-Host "[2/3] Building gui_enhanced.exe..." -ForegroundColor Yellow

if ($compiler -eq "cl.exe") {
    # MSVC build
    & cl.exe /std:c++latest /EHsc gui_enhanced.cpp user32.lib gdi32.lib shell32.lib /Fe:gui_enhanced.exe 2>&1
} else {
    # g++ or clang++ build
    & $compiler -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32 2>&1
}

if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ gui_enhanced.exe built successfully" -ForegroundColor Green
} else {
    Write-Host "✗ GUI build failed!" -ForegroundColor Red
    pause
    exit 1
}

Write-Host "[3/3] Launching GUI..." -ForegroundColor Yellow
Write-Host ""

Start-Process gui_enhanced.exe

Write-Host "✓ GUI launched successfully!" -ForegroundColor Green
Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Build Complete! GUI is now running." -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
