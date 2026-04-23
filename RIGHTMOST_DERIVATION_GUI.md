# Rightmost Derivation GUI for Do-While Compiler

## Quick Start

### Option 1: Automatic Build & Run (Recommended)
Double-click `BUILD_AND_RUN.bat` - this will:
1. Compile the compiler.exe
2. Compile the enhanced GUI (gui_enhanced.exe)
3. Launch the GUI automatically

### Option 2: Manual Commands
```batch
REM Build
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32

REM Run
gui_enhanced.exe
```

## What's New - Enhanced GUI Features

### 1. **Three-Tab Interface**

The new GUI organizes everything into three intuitive tabs:

#### Tab 1: Editor
- Write or edit your do-while source code
- **Load Button** - Load from `input.txt`
- **Save Button** - Save to `input.txt`
- Syntax: Same as before (int/float declarations, assignments, do-while loops)

#### Tab 2: Output
- **Compile** - Runs the compiler and shows output
- **AST** - Shows Abstract Syntax Tree (JSON format)
- **Symbols** - Shows Symbol Table (variable declarations)
- **TAC** - Shows Three-Address Code (unoptimized)
- **Opt TAC** - Shows optimized Three-Address Code

#### Tab 3: Derivation ⭐ NEW
This is the educational heart of the new GUI!
- **Complete Grammar** - All language production rules
- **Rightmost Derivation Trace** - Step-by-step parsing process
- **Parse Tree Visualization** - ASCII art tree showing structure
- **Key Observations** - Important points about parsing

### 2. **Understanding Rightmost Derivation**

The **Derivation tab** shows:

```
GRAMMAR PRODUCTIONS:
Program       ::= Declarations Statements
Statements    ::= Statement | Statement Statements
Statement     ::= Assignment | DoWhile | Block
DoWhile       ::= 'do' Block 'while' '(' Condition ')' ';'
Block         ::= '{' Statements '}'
Condition     ::= Expression RelOp Expression
Expression    ::= Term | Expression '+' Term | Expression '-' Term
Term          ::= Factor | Term '*' Factor | Term '/' Factor
Factor        ::= Identifier | Number | '(' Expression ')'

RIGHTMOST DERIVATION TRACE:
1. Program
   => Declarations Statements
   => Declarations Statement
   => Declarations DoWhile
   => Declarations 'do' Block 'while' '(' Condition ')' ';'

2. Block Expansion:
   => Declarations 'do' '{' Statements '}' 'while' '(' Condition ')' ';'

3. Statements (Rightmost expansion):
   => Declarations 'do' '{' Statements Statement '}' 'while' '(' Condition ')' ';'
   => Declarations 'do' '{' Statement Assignment '}' 'while' '(' Condition ')' ';'

PARSE TREE:
                    Program
                       |
        _______________|_______________
       |                               |
   Declarations                      DoWhile
    / | \                           /  |  \
  int x y z                        do Block while (...)
                                      / \
                                     {  Statements  }
                                        /   \
                                    Stmts  Stmt
                                     |       |
                                  Assign  Assign
```

## Example Workflow

### 1. Create a Program

In the **Editor** tab, write:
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

### 2. Save & Compile

- Click **Save** button
- Click **Compile** button
- Watch the compilation output

### 3. View Results

- Click **AST** to see the syntax tree
- Click **Symbols** to see variable info
- Click **TAC** to see three-address code
- Click **Opt TAC** to see optimized code

### 4. Study Parsing

- Go to **Derivation** tab
- Read the grammar and trace
- Study the parse tree
- Understand how rightmost derivation works

## Key Concepts - Rightmost Derivation

### What is Rightmost Derivation?

A derivation is a sequence of steps to generate a string from a grammar.

**Rightmost Derivation** means:
- At each step, expand the **rightmost nonterminal first**
- This matches how many parsers work (bottom-up parsing)

### Example: Parsing `do { x = 1; } while (x < 10);`

```
Program
  Declarations  Statements
      ↓         ↓
    empty    DoWhile
             /  |  \
            do Block while (Cond)
              /    \
             {   Statements  }
                  ↓
              Statement
                  ↓
              Assignment
                  ↓
              x = 1
```

**Rightmost trace:**
1. Expand Statement (rightmost nonterminal in Block)
2. Then expand Assignment
3. Then expand expressions within Assignment

### Why Rightmost Derivation Matters

1. **Matches Compiler Behavior** - Most parsers work bottom-up (rightmost)
2. **Shows Precedence** - How operators bind
3. **Educational** - Helps understand parsing order
4. **Debugging** - Can trace how code is interpreted

## Language Syntax

### Declarations
```c
int x, y, z;           // Integer variables
float a, b, c;         // Floating-point variables
```

### Statements
```c
// Assignment
x = 10;
y = x + 5;

// Do-While Loop
do {
    x = x + 1;
} while (x < 100);

// Block
{
    x = 1;
    y = 2;
}
```

### Expressions
```c
// Arithmetic
a + b                  // Addition
a - b                  // Subtraction
a * b                  // Multiplication
a / b                  // Division

// Relational (in while condition)
x < y                  // Less than
x > y                  // Greater than
x <= y                 // Less or equal
x >= y                 // Greater or equal
x == y                 // Equal
x != y                 // Not equal

// Parentheses
(a + b) * c            // Grouping
```

## Complete Example Programs

### Example 1: Simple Counter
```c
int i;
i = 0;
do {
    i = i + 1;
} while (i < 10);
```

**Parse tree highlights:**
- DoWhile statement
- Block with single assignment
- Condition: i < 10

### Example 2: Arithmetic
```c
int a, b, sum;
a = 5;
b = 3;
sum = a + b;
do {
    sum = sum * 2;
} while (sum < 100);
```

**Parse tree highlights:**
- Multiple declarations
- Binary expressions (addition, multiplication)
- Complex condition with previous variables

### Example 3: Nested Blocks
```c
int x, y;
x = 1;
y = 2;
do {
    {
        x = x + y;
    }
} while (x < 50);
```

**Parse tree highlights:**
- Nested block statements
- Multiple statements at different levels

## Compilation Pipeline

The compiler goes through these phases:

### 1. Lexical Analysis (Lexer)
- Breaks source code into tokens
- Recognizes keywords, identifiers, numbers, operators
- Reports lexical errors (bad tokens)

### 2. Syntax Analysis (Parser)
- Builds Abstract Syntax Tree (AST)
- Uses recursive descent parsing
- Follows the grammar rules
- Reports syntax errors (bad structure)

### 3. Semantic Analysis
- Type checking
- Ensures variables are declared before use
- Prevents duplicate declarations
- Type compatibility in operations

### 4. Code Generation (TAC)
- Generates Three-Address Code
- Intermediate representation
- Shows basic operations and jumps
- Not optimized

### 5. Optimization
- Constant folding (compile-time constants)
- Copy propagation (eliminate intermediate variables)
- Dead code elimination (remove unused assignments)

## Output Files

When you compile, these files are created:

| File | Purpose |
|------|---------|
| `ast.json` | Abstract Syntax Tree in JSON format |
| `symbol_table.txt` | Table of declared variables and their types |
| `output_tac.txt` | Three-Address Code (raw, unoptimized) |
| `optimized_tac.txt` | Three-Address Code (after optimization) |

## Tips for Learning

1. **Start Simple**
   - Begin with basic declarations and assignments
   - Add a simple do-while loop
   - Gradually make programs more complex

2. **Compare Results**
   - Look at AST to see structure
   - Compare TAC and optimized TAC
   - Understand what the compiler does

3. **Study the Derivation**
   - Read the grammar rules carefully
   - Follow the derivation trace step-by-step
   - Study the parse tree visualization

4. **Experiment**
   - Modify programs and recompile
   - Try different expressions and conditions
   - Push the limits of the language

5. **Understand Rightmost Derivation**
   - Notice which nonterminals expand first
   - See how it matches the parse tree
   - Connect to compiler parsing strategy

## Error Messages

The compiler provides helpful error messages:

| Error Type | Meaning |
|-----------|---------|
| Lexical Error | Invalid token or malformed number |
| Syntax Error | Invalid statement structure (line number given) |
| Undeclared Variable | Using a variable not declared |
| Duplicate Declaration | Declaring same variable twice |
| Type Mismatch | Using wrong type in expression |

## Technical Details

### Three-Address Code Format

Each TAC instruction is one of:
```
var = literal           // Assignment from constant
var1 = var2             // Copy assignment
var1 = var2 op var3     // Binary operation
if var op label         // Conditional jump
goto label              // Unconditional jump
label:                  // Label definition
```

### AST Node Types

- **DeclarationNode** - Variable declarations
- **AssignmentNode** - Assignments
- **DoWhileNode** - Do-while loops
- **BlockNode** - Blocks of statements
- **ConditionNode** - Conditions in while
- **BinaryExprNode** - Binary operations
- **IdentifierNode** - Variable references
- **NumberNode** - Numeric literals

## Building from Source

### Requirements
- **C++17 compiler** (g++, clang++, or cl.exe/MSVC)
- **Windows** (for GUI)
- **MinGW** recommended (get from https://winlibs.com/)

### Step-by-step Build

1. **Install MinGW** (if not already installed)
   - Download from https://winlibs.com/
   - Extract to `C:\mingw64`
   - Add to PATH

2. **Build Compiler**
   ```batch
   g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
   ```

3. **Build GUI**
   ```batch
   g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32
   ```

4. **Run GUI**
   ```batch
   gui_enhanced.exe
   ```

## Frequently Asked Questions

**Q: What language does this compiler support?**
A: A small subset of C with do-while loops, int/float variables, and basic arithmetic.

**Q: What is "rightmost derivation"?**
A: It's a parsing strategy that expands the rightmost nonterminal at each step, matching how bottom-up parsers work.

**Q: Why is the derivation important?**
A: It shows the order in which the parser processes your code, which helps understand how operators bind and how statements are structured.

**Q: Can I write infinite loops?**
A: Yes, but be careful - `do { } while (1);` will loop forever.

**Q: What are the optimization techniques used?**
A: Constant folding, copy propagation, and dead code elimination.

**Q: Can I optimize my own code?**
A: Not directly, but you can see what optimizations the compiler can and cannot perform by comparing TAC and optimized TAC.

## Project Files

| File | Purpose |
|------|---------|
| `gui_enhanced.cpp` | Enhanced GUI with derivation tab |
| `compiler.h` | Shared definitions (AST, tokens, etc.) |
| `main.cpp` | Compilation driver |
| `lexer.cpp` | Lexical analysis |
| `parser.cpp` | Syntax analysis and AST building |
| `semantic.cpp` | Semantic analysis and symbol table |
| `tac.cpp` | Three-address code generation |
| `optimizer.cpp` | TAC optimization |
| `build_simple.bat` | Simple build script |
| `BUILD_AND_RUN.bat` | Build and auto-launch GUI |
| `RIGHTMOST_DERIVATION_GUI.md` | This file |

## Support & Troubleshooting

### Build Issues
- Make sure g++ is in PATH
- Try running `build_simple.bat` first
- Install MinGW if compiler not found

### GUI Won't Start
- Check that input.txt exists
- Try running compiler.exe first from command line
- Check that gui_enhanced.exe was built successfully

### Compilation Errors
- Check syntax against grammar in Derivation tab
- Ensure all variables are declared
- Verify no duplicate declarations

## Future Enhancements

Possible improvements:
- Visual parse tree rendering
- Step-through debugging
- Variable value tracking
- More language features (if-else, for loops, functions)
- Code optimization suggestions

---

**Version:** 2.0 (Enhanced GUI with Derivation)  
**Release Date:** 2024  
**Language:** C++ (Compiler), C++ Windows API (GUI)  
**License:** Educational use

## Credits

Built for compiler design education. Demonstrates:
- Lexical analysis
- Recursive descent parsing
- Rightmost derivation
- Three-address code generation
- Basic code optimization
- Windows API GUI development
