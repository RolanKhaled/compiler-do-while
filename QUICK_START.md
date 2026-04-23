# Do-While Compiler - Quick Start Guide

## Project Contents

This folder contains a complete C++ compiler for a simplified do-while language.

### Source Files
- `compiler.h` — Header with AST definitions and interfaces
- `lexer.cpp` — Tokenization and lexical analysis
- `parser.cpp` — Recursive-descent parser and AST builder
- `semantic.cpp` — Semantic checking and symbol table
- `tac.cpp` — Three-address code (TAC) generation
- `optimizer.cpp` — TAC optimization (constant folding, copy propagation, dead code elimination)
- `main.cpp` — Compilation driver
- `gui.cpp` — Windows GUI (optional, not yet compiled)

### Configuration & Build
- `CMakeLists.txt` — CMake build configuration
- `build_simple.bat` — Automated build script for Windows
- `setup_mingw.bat` — MinGW environment setup

### Documentation & Examples
- `README.md` — Full project documentation
- `input.txt` — Sample source program
- `example_ast.json` — Example AST output
- `example_symbol_table.txt` — Example symbol table
- `example_output_tac.txt` — Example generated TAC
- `example_optimized_tac.txt` — Example optimized TAC

## Building the Compiler

### Windows (Recommended)
1. Ensure you have a C++ compiler (MinGW, MSVC, or Clang)
2. Run the build script:
   ```
   build_simple.bat
   ```
   This creates `compiler.exe`

### Linux/macOS or Manual Compile
```bash
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler
```

## Running the Compiler

1. Edit `input.txt` with your source program
2. Run:
   ```
   ./compiler.exe
   ```
3. Generated outputs appear in the same folder:
   - `ast.json` — Abstract Syntax Tree
   - `symbol_table.txt` — Symbol table
   - `output_tac.txt` — Raw TAC code
   - `optimized_tac.txt` — Optimized TAC code

## Language Syntax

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

Supported:
- Types: `int`, `float`
- Declarations: `type name1, name2;`
- Assignments: `name = expression;`
- Expressions: `+`, `-`, `*`, `/` with proper precedence
- Conditions: `<`, `>`, `<=`, `>=`, `==`, `!=`
- Loops: `do { ... } while (condition);`
- Blocks: `{ statement; statement; }`

## Compiler Phases

1. **Lexical Analysis** — Tokenizes source code
2. **Syntax Analysis** — Builds AST using recursive descent
3. **Semantic Analysis** — Validates declarations, types, scope
4. **TAC Generation** — Produces three-address code
5. **Optimization** — Applies constant folding, copy propagation, dead code elimination

## Error Handling

The compiler is strict and reports errors with line numbers:
- Lexical errors (invalid tokens, malformed numbers)
- Syntax errors (invalid statement structure)
- Semantic errors (undeclared variables, duplicate declarations, type mismatches)

## Next Steps

1. Build the compiler using `build_simple.bat`
2. Create test programs in `input.txt`
3. Run the compiler and inspect the outputs
4. Read `README.md` for full documentation

---

Project created for System Programming / Compiler Design course.
