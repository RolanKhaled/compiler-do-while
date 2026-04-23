# Simple C++ Compiler for a Do-While Language

## Overview
This compiler project implements a small structured language in C++.
It is built for a System Programming / Compiler Design course and follows a professional pipeline:
- lexical analysis
- syntax analysis
- semantic analysis
- intermediate code generation (three-address code)
- basic code optimization

Supported language constructs:
- `int` and `float` declarations
- arithmetic expressions
- assignment statements
- `do-while` loops
- block statements using `{}`

The compiler is strict and reports errors with line numbers.

## Project Files
- `compiler.h` — shared AST, token, error, and interface definitions
- `lexer.cpp` — tokenization and lexical validation
- `parser.cpp` — recursive-descent parser and AST builder
- `semantic.cpp` — semantic checking and symbol table generation
- `tac.cpp` — three-address code generation
- `optimizer.cpp` — simple TAC optimizations
- `main.cpp` — compilation driver and file I/O
- `CMakeLists.txt` — build configuration
- `input.txt` — sample source program
- `ast.json` — example AST output
- `symbol_table.txt` — example symbol table output
- `output_tac.txt` — generated TAC output
- `optimized_tac.txt` — optimized TAC output

## Building
The compiler uses modern C++ (C++17). Build with your compiler of choice.

### Using CMake
```bash
cd C:\Users\HP\compiler_cpp
cmake -S . -B build
cmake --build build
```

### Using g++ directly
```bash
cd C:\Users\HP\compiler_cpp
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
```

## Running
Save your source program in `input.txt`, then execute:

```bash
./compiler.exe
```

If you want a graphical frontend, build and run `compiler_gui.exe` after compiling the GUI.

The compiler produces:
- `ast.json`
- `symbol_table.txt`
- `output_tac.txt`
- `optimized_tac.txt`

## Sample Input
Contents of `input.txt`:
```c
int x, y;
float z;
x = 0;
y = 5;
z = 2.5;

do {
    x = x + 1;
    y = y + x;
} while (x < y);
```

## Sample Outputs
- `ast.json` contains the AST in valid JSON format.
- `symbol_table.txt` lists declared variables with types and declaration lines.
- `output_tac.txt` contains the generated three-address code.
- `optimized_tac.txt` contains the TAC after constant folding, copy propagation, and dead-code elimination.

## Error Handling
The compiler reports:
- lexical errors for invalid tokens or malformed numbers
- syntax errors for invalid statement structure
- undeclared variables
- duplicate declarations
- type mismatches in assignments and conditions

## Notes
This project is designed to be easy to read and extend. The code is separated into modules so each compiler phase is clear and testable.
