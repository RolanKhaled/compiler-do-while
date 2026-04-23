# Do-While Compiler GUI - Auto Launch Script
# This script builds and launches the GUI automatically

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Do-While Compiler GUI Builder" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

$projectPath = "c:\Users\rolan\OneDrive\Desktop\compiler_project"
Set-Location $projectPath

# Check if compiler exists
if (-not (Test-Path "compiler.exe")) {
    Write-Host "[1/3] Building compiler.exe..." -ForegroundColor Yellow
    g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe 2>&1
    if ($LASTEXITCODE -eq 0) {
        Write-Host "✓ compiler.exe built" -ForegroundColor Green
    } else {
        Write-Host "✗ Compiler build failed!" -ForegroundColor Red
        pause
        exit 1
    }
} else {
    Write-Host "[1/3] compiler.exe already exists" -ForegroundColor Green
}

# Build GUI
Write-Host "[2/3] Building gui_enhanced.exe..." -ForegroundColor Yellow
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32 2>&1
if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ gui_enhanced.exe built" -ForegroundColor Green
} else {
    Write-Host "✗ GUI build failed!" -ForegroundColor Red
    pause
    exit 1
}

# Launch GUI
Write-Host "[3/3] Launching GUI..." -ForegroundColor Yellow
Write-Host ""
Start-Process gui_enhanced.exe
Write-Host "✓ GUI launched!" -ForegroundColor Green
Write-Host ""
Write-Host "GUI is now running in a separate window." -ForegroundColor Cyan
Write-Host ""
pause
