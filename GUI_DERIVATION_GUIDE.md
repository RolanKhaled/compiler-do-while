# Do-While Compiler - Enhanced GUI with Rightmost Derivation

## Overview

This enhanced GUI provides a comprehensive interface for compiling and analyzing do-while language programs, with special focus on understanding the **rightmost derivation** and parsing process.

## Features

### Three Tabs

1. **Editor Tab**
   - Source code editing area
   - Load/Save buttons to manage input files
   - Write your do-while program here

2. **Output Tab**
   - Displays compilation results:
     - Abstract Syntax Tree (AST) in JSON format
     - Symbol Table with variable declarations
     - Three-Address Code (TAC) - intermediate representation
     - Optimized TAC - after constant folding and dead code elimination

3. **Derivation Tab**
   - **Complete grammar production rules** for the language
   - **Rightmost derivation trace** showing the parsing process step-by-step
   - **Parse tree visualization** demonstrating how do-while statements are parsed
   - Educational reference for understanding compiler parsing

## How to Use

### Quick Start

1. **Build and Run:**
   ```batch
   RUN.bat
   ```
   This compiles the compiler and GUI, then launches the GUI.

2. **Or build separately:**
   - Compile: `g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe`
   - GUI: `g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32`
   - Run: `gui_enhanced.exe`

### Basic Workflow

1. **Enter your code** in the Editor tab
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

2. **Click "Save"** to save your code to `input.txt`

3. **Click "Compile"** to compile your program
   - View compilation output in the Output tab
   - Errors will be displayed with line numbers

4. **View Results:**
   - Click **"AST"** to see the abstract syntax tree
   - Click **"Symbols"** to see the symbol table
   - Click **"TAC"** to see the three-address code
   - Click **"Opt TAC"** to see optimized code

5. **Study Derivation:**
   - Go to the **Derivation tab** to see how do-while statements are parsed
   - Follow the rightmost derivation trace to understand parsing order

## Understanding Rightmost Derivation

The Derivation tab shows:

### Grammar Productions
```
Program       ::= Declarations Statements
Statements    ::= Statement | Statement Statements
Statement     ::= Assignment | DoWhile | Block
DoWhile       ::= 'do' Block 'while' '(' Condition ')' ';'
Block         ::= '{' Statements '}'
Condition     ::= Expression RelOp Expression
```

### Example: Parsing a Do-While Loop

For the program:
```c
do {
    x = x + 1;
} while (x < 10);
```

**Rightmost derivation** (last nonterminal first):
1. Program
2. => Declarations Statements
3. => Declarations DoWhile
4. => Declarations 'do' Block 'while' '(' Condition ')' ';'
5. => Declarations 'do' '{' Statements '}' 'while' '(' Condition ')' ';'
6. => ... (continue expanding from the rightmost nonterminal)

**Key observations:**
- DoWhile is the main statement in the program
- The block body contains multiple statements
- Condition uses relational operators (< > <= >= == !=)
- Parsing proceeds from right to left at each level

## Language Features

### Declarations
- `int x, y, z;` - Integer variables
- `float a, b;` - Floating-point variables

### Statements
- **Assignment:** `x = expression;`
- **Do-While:** `do { statements } while (condition);`
- **Block:** `{ statement1 statement2 ... }`

### Expressions
- Arithmetic: `a + b`, `a - b`, `a * b`, `a / b`
- Relational: `x < y`, `x > y`, `x <= y`, `x >= y`, `x == y`, `x != y`
- Parentheses: `(expression)`

### Example Programs

**Simple Loop:**
```c
int count;
count = 0;
do {
    count = count + 1;
} while (count < 10);
```

**Nested Calculations:**
```c
int x, y, z;
float result;
x = 5;
y = 3;
z = x + y;
result = z * 2.5;
do {
    x = x - 1;
} while (x > 0);
```

## Compilation Process

The compiler performs these stages:

1. **Lexical Analysis (Lexer)** - Tokenizes source code
2. **Syntax Analysis (Parser)** - Builds AST using recursive descent parsing
3. **Semantic Analysis** - Type checking, symbol table generation
4. **Intermediate Code Generation** - Produces Three-Address Code
5. **Code Optimization** - Constant folding, dead code elimination

## Output Files

Generated after compilation:
- `ast.json` - Abstract Syntax Tree in JSON format
- `symbol_table.txt` - Variable declarations and types
- `output_tac.txt` - Original Three-Address Code
- `optimized_tac.txt` - Optimized Three-Address Code

## Keyboard Shortcuts

- `Ctrl+A` - Select all (in editor)
- `Ctrl+C` - Copy
- `Ctrl+V` - Paste
- `Ctrl+Z` - Undo (in editor)

## Error Handling

The compiler reports:
- **Lexical Errors** - Invalid tokens or malformed numbers
- **Syntax Errors** - Invalid statement structure (line number provided)
- **Semantic Errors:**
  - Undeclared variables
  - Duplicate declarations
  - Type mismatches

Errors appear in the Output tab with line numbers for easy debugging.

## Tips for Learning

1. **Start with simple programs** - Begin with basic declarations and assignments
2. **Study the derivation** - Use the Derivation tab to understand parsing
3. **Compare TAC and optimized TAC** - See how optimization improves code
4. **Watch AST** - Understand how your code is represented internally
5. **Experiment** - Modify programs and recompile to see changes

## Technical Details

### AST Node Types
- **Declaration** - Variable declarations
- **Assignment** - Variable assignments
- **DoWhile** - Do-while loops
- **Block** - Statement blocks
- **Condition** - Relational conditions
- **BinaryExpr** - Arithmetic operations
- **Identifier** - Variable references
- **Number** - Numeric literals

### TAC Instructions
- `var = literal` - Assignment from constant
- `var1 = var2` - Copy assignment
- `var1 = var2 op var3` - Binary operation
- `if var op label` - Conditional jump
- `goto label` - Unconditional jump

## Building from Source

### Requirements
- C++17 compiler (g++, clang++, or MSVC)
- Windows (for GUI)
- MinGW recommended for ease of setup

### Compilation
```bash
# Build compiler
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe

# Build GUI
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32
```

## Support

For questions or issues:
1. Check the grammar in the Derivation tab
2. Verify variable declarations before use
3. Ensure proper syntax for do-while loops
4. Review the generated AST for structure validation

---

**Version:** 1.0  
**Last Updated:** 2024  
**Language:** C++ (Compiler), Windows API (GUI)
