#!/usr/bin/env python3
import subprocess
import sys
import os

os.chdir(r'c:\Users\rolan\OneDrive\Desktop\compiler_project')

print("=" * 60)
print("Do-While Compiler with Enhanced Derivation GUI")
print("=" * 60)
print()

# Try to find C++ compiler
compilers = ['g++', 'clang++', 'cl.exe']
compiler = None

for cc in compilers:
    try:
        subprocess.run([cc, '--version'], capture_output=True, timeout=5)
        compiler = cc
        print(f"Found compiler: {cc}")
        break
    except:
        pass

if not compiler:
    print("ERROR: No C++ compiler found!")
    print("Please install MinGW, Clang, or Visual Studio")
    sys.exit(1)

print()
print("[1/2] Building compiler.exe...")
try:
    cmd = [compiler, '-std=c++17', 'main.cpp', 'lexer.cpp', 'parser.cpp', 
           'semantic.cpp', 'tac.cpp', 'optimizer.cpp', '-o', 'compiler.exe']
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode == 0:
        print("✓ compiler.exe built successfully")
    else:
        print("✗ Compiler build failed:")
        print(result.stderr)
        sys.exit(1)
except Exception as e:
    print(f"✗ Error: {e}")
    sys.exit(1)

print()
print("[2/2] Building gui_enhanced.exe...")
try:
    if compiler == 'cl.exe':
        cmd = [compiler, '/std:c++17', '/EHsc', 'gui_enhanced.cpp', '/Fe:gui_enhanced.exe', 
               'user32.lib', 'gdi32.lib', 'shell32.lib']
    else:
        cmd = [compiler, '-std=c++17', 'gui_enhanced.cpp', '-o', 'gui_enhanced.exe', 
               '-luser32', '-lgdi32', '-lshell32']
    
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode == 0:
        print("✓ gui_enhanced.exe built successfully")
    else:
        print("✗ GUI build failed:")
        print(result.stderr)
        sys.exit(1)
except Exception as e:
    print(f"✗ Error: {e}")
    sys.exit(1)

print()
print("=" * 60)
print("Build successful!")
print("=" * 60)
print()
print("Running gui_enhanced.exe...")
print()

try:
    subprocess.Popen(['gui_enhanced.exe'])
except Exception as e:
    print(f"Error launching GUI: {e}")
    sys.exit(1)
