# VISUAL GUIDE - Do-While Compiler Rightmost Derivation GUI

## 🎨 GUI Layout

```
┌─────────────────────────────────────────────────────────────────────┐
│  Do-While Compiler - Rightmost Derivation    [_][□][X]              │
├─────────────────────────────────────────────────────────────────────┤
│  ┌─ Editor ──┬─ Output ──┬─ Derivation ─┐                           │
│  │                                        │  [Load]  [Save]         │
│  │                                        │  [Compile]              │
│  │  Source Code Area                      │  [AST]   [Symbols]      │
│  │  ─────────────────────────────────     │  [TAC]   [Opt TAC]      │
│  │ int x, y;                              │                         │
│  │ float z;                               │                         │
│  │ x = 0;                                 │                         │
│  │ y = 5;                                 │                         │
│  │ z = 2.5;                               │                         │
│  │                                        │                         │
│  │ do {                                   │                         │
│  │     x = x + 1;                         │                         │
│  │     y = y + x;                         │                         │
│  │ } while (x < y);                       │                         │
│  │                                        │                         │
│  ├────────────────────────────────────────┤                         │
│  │ Output Area                            │                         │
│  │ ─────────────────────────────────     │                         │
│  │ Compiler output shows here...          │                         │
│  │ Compilation completed successfully    │                         │
│  │ Outputs generated:                    │                         │
│  │   ast.json                             │                         │
│  │   symbol_table.txt                    │                         │
│  │   output_tac.txt                      │                         │
│  │   optimized_tac.txt                   │                         │
│  │                                        │                         │
│  └─────────────────────────────────────────────────────────────────┘
│  Status: Ready
└─────────────────────────────────────────────────────────────────────┘
```

## 📑 Tab Descriptions

### Tab 1: EDITOR
```
┌─────────────────────────────────────┐
│ Source Code Editor                  │
├─────────────────────────────────────┤
│                                     │
│ [Load]  [Save]  [Compile]          │
│                                     │
│ Your program goes here:            │
│                                     │
│ int x, y;                          │
│ float z;                           │
│ x = 0;                             │
│ y = 5;                             │
│ z = 2.5;                           │
│                                     │
│ do {                               │
│     x = x + 1;                     │
│     y = y + x;                     │
│ } while (x < y);                   │
│                                     │
│ Monospace Font (Courier New 14pt)  │
│                                     │
└─────────────────────────────────────┘
```

### Tab 2: OUTPUT
```
┌──────────────────────────────────────┐
│ Compilation Results                  │
├──────────────────────────────────────┤
│                                      │
│ [Compile] [AST] [Symbols] [TAC] [Opt TAC]
│                                      │
│ Compiler output:                    │
│                                      │
│ > Compilation completed successfully│
│ > Outputs generated:                │
│ >   ast.json                        │
│ >   symbol_table.txt                │
│ >   output_tac.txt                  │
│ >   optimized_tac.txt               │
│                                      │
│ Or click buttons to view files:     │
│ - AST: Abstract Syntax Tree         │
│ - Symbols: Variable declarations    │
│ - TAC: Three-Address Code           │
│ - Opt TAC: Optimized TAC            │
│                                      │
└──────────────────────────────────────┘
```

### Tab 3: DERIVATION (⭐ NEW - Main Feature)
```
┌────────────────────────────────────────────────────────────┐
│ RIGHTMOST DERIVATION & GRAMMAR                            │
├────────────────────────────────────────────────────────────┤
│                                                            │
│ GRAMMAR PRODUCTIONS:                                      │
│ ═════════════════════                                      │
│ Program       ::= Declarations Statements                 │
│ Statements    ::= Statement | Statement Statements       │
│ Statement     ::= Assignment | DoWhile | Block           │
│ DoWhile       ::= 'do' Block 'while' '(' Condition ')'   │
│ Block         ::= '{' Statements '}'                      │
│ Condition     ::= Expression RelOp Expression            │
│ Expression    ::= Term | Expression '+' Term            │
│ Term          ::= Factor | Term '*' Factor               │
│ Factor        ::= Identifier | Number | '(' Expr ')'     │
│                                                            │
│ RIGHTMOST DERIVATION TRACE:                              │
│ ═════════════════════════════                             │
│ 1. Program                                                │
│    => Declarations Statements                            │
│    => Declarations DoWhile                               │
│    => Declarations 'do' Block 'while' (...) ';'         │
│                                                            │
│ 2. Block Expansion:                                      │
│    => Declarations 'do' '{' Statements '}' while (...)   │
│                                                            │
│ 3. Statements (Rightmost):                               │
│    => Declarations 'do' '{' Stmts Stmt '}' while (...)  │
│    => Declarations 'do' '{' Stmt Assign '}' while (...) │
│                                                            │
│ PARSE TREE:                                              │
│ ══════════                                                │
│                 Program                                   │
│                    |                                      │
│      _______________|_______________                     │
│     |                               |                    │
│   Decl.                          DoWhile                  │
│   / | \                         /  |  \                  │
│ int x y z                    do Block while (...)        │
│                                 / \                       │
│                                { Stmts }                  │
│                                  /  \                     │
│                              Stmts  Stmt                 │
│                               |      |                   │
│                           Assign  Assign                 │
│                            |       |                     │
│                        x=x+1    y=y+x                   │
│                                                            │
└────────────────────────────────────────────────────────────┘
```

## 🔄 Workflow Diagram

```
                    START
                      |
                      ↓
            [Launch BUILD_AND_RUN.bat]
                      |
          ┌───────────┴───────────┐
          ↓                       ↓
    Build compiler         Build GUI
        |                      |
        └───────────┬──────────┘
                    ↓
            GUI Window Opens
                    |
        ┌───────────┴────────────┐
        ↓                        ↓
    EDITOR TAB             OUTPUT TAB (Start here)
        |                        |
    Write code          [Compile] button
        |                        |
    [Save] button        ↓─────────────────┐
        |               |         |        |
        └──────────────┤      Other View  |
                   │              │        |
                [Compile]      [AST]   [Symbols]
                   │          [TAC]   [Opt TAC]
                   └────────────┬─────────┘
                                ↓
                    ✓ View Results
                    ✓ Check for errors
                                |
                                ↓
                         DERIVATION TAB
                                |
                    Study rightmost derivation
                    Understand parse tree
                    Learn how compiler parses
                                |
                                ↓
                            Success! ✓
```

## 📊 Compilation Pipeline

```
INPUT: input.txt
  |
  ↓ LEXER (lexer.cpp)
  | Tokenizes source code
  | Recognizes: keywords, identifiers, numbers, operators
  |
  ↓ PARSER (parser.cpp)
  | Builds Abstract Syntax Tree (AST)
  | Performs rightmost derivation
  | Generates: ast.json
  |
  ↓ SEMANTIC ANALYZER (semantic.cpp)
  | Type checking
  | Symbol table generation
  | Generates: symbol_table.txt
  |
  ↓ TAC GENERATOR (tac.cpp)
  | Three-Address Code generation
  | Generates: output_tac.txt
  |
  ↓ OPTIMIZER (optimizer.cpp)
  | Constant folding
  | Dead code elimination
  | Copy propagation
  | Generates: optimized_tac.txt
  |
  ✓ SUCCESS
```

## 🎯 Example: Understanding Derivation

### Your Program:
```c
do {
    x = 1;
} while (x < 10);
```

### Grammar Says:
```
Statement     ::= DoWhile
DoWhile       ::= 'do' Block 'while' '(' Condition ')' ';'
Block         ::= '{' Statements '}'
Statements    ::= Statement
Statement     ::= Assignment
Assignment    ::= Identifier '=' Expression
Expression    ::= Number
Condition     ::= Expression '<' Expression
```

### Rightmost Derivation:
```
Step 1: Statement
Step 2: DoWhile                           (expand DoWhile)
Step 3: 'do' Block 'while' '(' Cond ')'  (expand DoWhile production)
Step 4: 'do' '{' Statements '}' ...       (expand Block)
Step 5: 'do' '{' Statement '}' ...        (expand Statements)
Step 6: 'do' '{' Assignment '}' ...       (expand Statement)
Step 7: 'do' '{' x = Expression '}' ...   (expand Assignment)
Step 8: 'do' '{' x = 1 '}' ...            (expand Expression)
Step 9: 'do' '{' x = 1 '}' 'while' '(' x < 10 ')' ';'  (complete)
```

### Parse Tree (Visual):
```
            DoWhile
           /   |   \
         'do' Block 'while' Cond ';'
              / \
            '{' Stmts '}'
                  |
              Statement
                  |
              Assignment
               / | \
              x '=' 1

And in Condition:
            Condition
             /  |  \
            x '<' 10
```

## 📝 File Locations & Purpose

```
PROJECT ROOT: c:\Users\rolan\OneDrive\Desktop\compiler_project\

EXECUTABLE FILES:
├─ BUILD_AND_RUN.bat      → One-click build & run
├─ RUN.bat                → Simple launcher
└─ build_simple.bat       → Alternative build

DOCUMENTATION:
├─ START_HERE.md                  → Quick start (READ FIRST!)
├─ RIGHTMOST_DERIVATION_GUI.md    → Detailed guide (13 KB)
├─ GUI_DERIVATION_GUIDE.md        → Quick reference
└─ IMPLEMENTATION_SUMMARY.txt     → This project summary

COMPILER SOURCE CODE:
├─ compiler.h              → Shared definitions
├─ main.cpp                → Compilation driver
├─ lexer.cpp               → Tokenization
├─ parser.cpp              → Syntax analysis
├─ semantic.cpp            → Type checking & symbol table
├─ tac.cpp                 → Three-address code generation
└─ optimizer.cpp           → Code optimization

GUI SOURCE CODE:
├─ gui_enhanced.cpp        → NEW: Enhanced GUI with derivation
└─ gui.cpp                 → Original GUI (optional)

CONFIG & BUILD:
├─ CMakeLists.txt          → CMake configuration
└─ setup_mingw.bat         → MinGW setup helper

SAMPLE FILES:
├─ input.txt               → Your source code goes here
├─ example_ast.json        → Example output
├─ example_symbol_table.txt → Example output
├─ example_output_tac.txt   → Example output
└─ example_optimized_tac.txt → Example output
```

## 🚀 Quick Reference

### To Get Started:
```
1. Double-click: BUILD_AND_RUN.bat
2. Wait for compilation
3. GUI opens automatically
4. Write code in Editor tab
5. Click Save
6. Click Compile
7. View results in Output tab
8. Study Derivation tab
```

### Button Functions:

**Editor Tab:**
- `Load` → Load code from input.txt
- `Save` → Save code to input.txt
- `Compile` → Run compiler

**Output Tab:**
- `Compile` → Build your code
- `AST` → View syntax tree
- `Symbols` → View variable table
- `TAC` → View intermediate code
- `Opt TAC` → View optimized code

### Keyboard Shortcuts:
- `Ctrl+A` → Select all (in editor)
- `Ctrl+C` → Copy text
- `Ctrl+V` → Paste text

## 💾 Output Files Reference

After each compilation, these are created:

| File | Type | Contains |
|------|------|----------|
| `ast.json` | JSON | Abstract Syntax Tree structure |
| `symbol_table.txt` | Text | Variables, types, line numbers |
| `output_tac.txt` | Text | Three-address code (original) |
| `optimized_tac.txt` | Text | Three-address code (optimized) |

---

**Ready to explore the rightmost derivation of your do-while programs?**

**Start with:** `BUILD_AND_RUN.bat`
