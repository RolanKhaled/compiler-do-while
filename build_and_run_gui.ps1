cd 'c:\Users\rolan\OneDrive\Desktop\compiler_project'

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Building Do-While Compiler + Derivation GUI" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Find compiler
$compiler = $null
foreach ($cc in @('g++', 'clang++')) {
    try {
        $output = & $cc --version 2>&1
        if ($LASTEXITCODE -eq 0) {
            $compiler = $cc
            Write-Host "Found compiler: $cc" -ForegroundColor Green
            break
        }
    } catch {}
}

if (-not $compiler) {
    Write-Host "ERROR: No C++ compiler found!" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "[1/2] Building compiler.exe..." -ForegroundColor Yellow
$result = & $compiler -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe 2>&1
if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ compiler.exe built successfully" -ForegroundColor Green
} else {
    Write-Host "✗ Compiler build failed:" -ForegroundColor Red
    Write-Host $result
    exit 1
}

Write-Host ""
Write-Host "[2/2] Building gui_enhanced.exe..." -ForegroundColor Yellow
$result = & $compiler -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32 2>&1
if ($LASTEXITCODE -eq 0) {
    Write-Host "✓ gui_enhanced.exe built successfully" -ForegroundColor Green
} else {
    Write-Host "✗ GUI build failed:" -ForegroundColor Red
    Write-Host $result
    exit 1
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Build successful!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "Launching gui_enhanced.exe..." -ForegroundColor Yellow
Write-Host ""

Start-Process gui_enhanced.exe
