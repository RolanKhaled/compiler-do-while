# Do-While Compiler with Rightmost Derivation GUI - START HERE

## 🚀 Quick Start (30 seconds)

### For Windows Users:
1. **Double-click:** `BUILD_AND_RUN.bat`
2. Wait for compilation to complete
3. GUI window opens automatically
4. Done! ✅

### For Command Line Users:
```batch
BUILD_AND_RUN.bat
```

That's it! The GUI will launch with everything ready to go.

---

## 📖 What You'll Get

### Enhanced GUI with 3 Tabs:

**Tab 1: Editor** 
- Write your do-while programs
- Load/Save buttons for input.txt

**Tab 2: Output** 
- Compilation results
- AST, Symbol Table, TAC, Optimized TAC
- Error messages with line numbers

**Tab 3: Derivation** ⭐ **NEW - The Main Feature!**
- Complete grammar rules
- Rightmost derivation trace (step-by-step)
- Parse tree visualization
- Educational reference

---

## 💡 What is Rightmost Derivation?

It's a parsing technique that shows how a compiler parses your code **step-by-step**.

### Simple Example:
```
Your code:
    do { x = 1; } while (x < 10);

Parse tree (rightmost derivation):
    Program
      ├─ Declarations
      └─ DoWhile
           ├─ 'do'
           ├─ Block
           │    ├─ '{'
           │    ├─ Statements
           │    │    └─ Assignment (x = 1)
           │    └─ '}'
           ├─ 'while'
           ├─ Condition (x < 10)
           └─ ';'
```

The **Derivation tab** shows the exact steps the parser took!

---

## 🎯 Example Workflow

### 1. Write Code
Go to **Editor** tab and type:
```c
int x, y;
x = 0;
y = 5;

do {
    x = x + 1;
    y = y + x;
} while (x < y);
```

### 2. Save & Compile
- Click **Save** button (saves to input.txt)
- Click **Compile** button
- Watch output in Output tab

### 3. View Results
- Click **AST** - See syntax tree
- Click **Symbols** - See variables
- Click **TAC** - See three-address code
- Click **Opt TAC** - See optimized code

### 4. Understand Parsing
- Go to **Derivation** tab
- Read the grammar
- Follow the rightmost derivation trace
- Study the ASCII parse tree

---

## 📚 Supported Language Features

### Variables
```c
int x, y, z;              // Integers
float a, b;               // Floating-point
```

### Operations
```c
a + b                     // Addition
a - b                     // Subtraction
a * b                     // Multiplication
a / b                     // Division
```

### Conditions (in while clauses)
```c
x < y                     // Less than
x > y                     // Greater than
x <= y                    // Less or equal
x >= y                    // Greater or equal
x == y                    // Equal
x != y                    // Not equal
```

### Statements
```c
x = 10;                   // Assignment

do {                      // Do-while loop
    x = x + 1;
} while (x < 100);

{                         // Block
    x = 1;
    y = 2;
}
```

---

## 🔧 Building Manually (if needed)

### Build Compiler
```bash
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
```

### Build GUI
```bash
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32
```

### Run GUI
```bash
gui_enhanced.exe
```

---

## 📁 Project Structure

```
compiler_project/
├── gui_enhanced.cpp           ← NEW: Enhanced GUI with derivation
├── compiler.h                 ← Shared definitions
├── main.cpp                   ← Compilation driver
├── lexer.cpp                  ← Tokenization
├── parser.cpp                 ← Parsing (builds AST)
├── semantic.cpp               ← Type checking, symbol table
├── tac.cpp                    ← Three-address code generation
├── optimizer.cpp              ← Code optimization
├── input.txt                  ← Your source code
├── BUILD_AND_RUN.bat          ← One-click build & run
└── Documentation/
    ├── START_HERE.md          ← THIS FILE
    ├── RIGHTMOST_DERIVATION_GUI.md  ← Detailed guide
    └── GUI_DERIVATION_GUIDE.md      ← Quick reference
```

---

## 🎓 Learning Path

### Step 1: Start Simple
```c
int x;
x = 0;
do {
    x = x + 1;
} while (x < 10);
```
→ Compile and check the AST

### Step 2: Add Variables
```c
int a, b;
a = 5;
b = 3;
do {
    a = a + b;
} while (a < 50);
```
→ See how multiple variables appear in symbol table

### Step 3: Understand Derivation
- Go to **Derivation** tab
- Study grammar rules
- Follow the trace for your program
- Connect to the AST

### Step 4: Study TAC
```c
int x, y;
x = 10;
y = 20;
do {
    x = x + y;
} while (x < 100);
```
→ Compare **TAC** and **Opt TAC** tabs
→ See what optimizations are applied

### Step 5: Complex Programs
```c
int count, sum, i;
count = 0;
sum = 0;
i = 1;
do {
    sum = sum + i;
    count = count + 1;
    i = i + 1;
} while (count < 10);
```
→ Trace through the full compilation pipeline

---

## 🐛 Troubleshooting

### GUI won't compile
- Make sure you have g++ installed
- If not found, install from: https://winlibs.com/
- Extract to `C:\mingw64`

### Compilation of your code fails
- Check syntax against grammar in Derivation tab
- Ensure all variables declared with `int` or `float`
- Make sure no duplicate variable names
- Verify proper do-while syntax: `do { } while (condition);`

### No output files generated
- Click Compile button again
- Check that input.txt is valid
- Look for error messages in Output tab

---

## 📊 Understanding the Outputs

### AST (Abstract Syntax Tree)
Shows the structure of your code as a tree.
```json
{
  "node": "Program",
  "declarations": [...],
  "statements": [...]
}
```

### Symbol Table
Lists all variables with their types:
```
Name | Type | Declared Line
-----|------|---------------
x    | int  | 1
y    | int  | 2
z    | float| 3
```

### TAC (Three-Address Code)
Low-level intermediate representation:
```
1: t1 = x + 1
2: x = t1
3: t2 = y + x
4: y = t2
5: if x < y goto 1
```

### Optimized TAC
Same as TAC but with optimizations applied (constant folding, dead code removal, etc.)

---

## ⚙️ Compilation Stages

The compiler performs 5 stages:

1. **Lexer** - Breaks code into tokens
   - Recognizes keywords, numbers, operators
   - Reports lexical errors

2. **Parser** - Builds Abstract Syntax Tree
   - Follows grammar rules
   - Performs rightmost derivation
   - Reports syntax errors

3. **Semantic Analyzer** - Type checking
   - Ensures variables declared
   - No duplicate declarations
   - Type compatibility

4. **TAC Generator** - Creates intermediate code
   - Three-address format
   - Unoptimized

5. **Optimizer** - Improves intermediate code
   - Constant folding
   - Copy propagation
   - Dead code elimination

---

## 🎯 Key Concepts

### Rightmost Derivation
Parsing strategy that expands the **rightmost nonterminal first** at each step. This matches how real compilers work.

### Three-Address Code (TAC)
Intermediate representation where each instruction has at most 3 operands:
- `a = b op c` (binary operation)
- `a = b` (assignment)
- `if a op b goto label` (conditional jump)

### Abstract Syntax Tree (AST)
Tree representation of program structure, showing how code breaks down into declarations, statements, expressions, etc.

### Symbol Table
Database of all declared variables with their types and line numbers. Used for error checking.

---

## 📝 Tips & Tricks

✅ **DO:**
- Start with simple programs and build up
- Study the grammar in Derivation tab
- Compare TAC before and after optimization
- Experiment with different code patterns

❌ **DON'T:**
- Use undefined variables
- Declare the same variable twice
- Put invalid types in expressions
- Forget semicolons after statements

---

## 🌟 What Makes This GUI Special

1. **Three-Tab Interface** - Everything organized
2. **Rightmost Derivation Visualization** - See exactly how parsing works
3. **Grammar Rules Display** - Reference while coding
4. **Parse Tree ASCII Art** - Understand structure visually
5. **Complete Pipeline** - See all compilation stages
6. **Educational Focus** - Perfect for learning compilers

---

## 📖 For More Information

- **Quick Guide:** `GUI_DERIVATION_GUIDE.md`
- **Full Documentation:** `RIGHTMOST_DERIVATION_GUI.md`
- **Original README:** `README.md`

---

## 🎓 Learning Compiler Design

This project demonstrates:
- ✅ Lexical Analysis
- ✅ Syntax Analysis (Recursive Descent)
- ✅ Rightmost Derivation
- ✅ Abstract Syntax Trees
- ✅ Semantic Analysis
- ✅ Three-Address Code Generation
- ✅ Basic Code Optimization
- ✅ Windows GUI Development

Perfect for understanding how real compilers work!

---

## Ready to Go?

### Option 1: One-Click Start
Double-click: **`BUILD_AND_RUN.bat`**

### Option 2: Command Line
```batch
BUILD_AND_RUN.bat
```

### Option 3: Manual Build
```batch
g++ -std=c++17 main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp -o compiler.exe
g++ -std=c++17 gui_enhanced.cpp -o gui_enhanced.exe -luser32 -lgdi32 -lshell32
gui_enhanced.exe
```

---

**Happy Compiler Learning! 🎉**

Questions? Check the documentation files or study the Derivation tab for grammar rules.
