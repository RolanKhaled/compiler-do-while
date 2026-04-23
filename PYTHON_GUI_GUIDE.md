# 🐍 Python GUI - No Compiler Needed!

## ✨ Why Python?

✅ No C++ compiler needed  
✅ No MinGW installation  
✅ Works immediately if Python is installed  
✅ Same beautiful 3-tab interface  
✅ Built-in tkinter (no extra packages)  

## 🚀 How to Run

### Option 1: Double-Click (Easiest)
Simply double-click: **`run_gui.bat`**

### Option 2: From Command Prompt
```batch
cd c:\Users\rolan\OneDrive\Desktop\compiler_project
python gui.py
```

### Option 3: From PowerShell
```powershell
cd c:\Users\rolan\OneDrive\Desktop\compiler_project
python gui.py
```

That's it! The GUI should launch immediately.

---

## ⚙️ Requirements

### You Need:
- **Python 3.6+** installed
- That's it! tkinter comes built-in with Python

### You DON'T Need:
- ❌ C++ compiler (g++, MSVC, etc.)
- ❌ MinGW installation
- ❌ Visual Studio
- ❌ Any extra Python packages

### Check if Python is Installed:
Open Command Prompt and run:
```
python --version
```

If you see a version number (like "Python 3.10.5"), you're good to go!

---

## 📥 Install Python (If Needed)

If Python isn't installed:

1. Go to: https://www.python.org/downloads/
2. Download the latest version
3. Run the installer
4. **IMPORTANT:** Check "Add Python to PATH"
5. Click "Install Now"
6. Restart Command Prompt
7. Run the GUI!

---

## 🎯 What the GUI Does

### Editor Tab
- Write your do-while code
- Load/Save buttons
- Sample code included

### Output Tab  
- Compile button (runs compiler.exe)
- View AST, Symbol Table, TAC, Optimized TAC
- See all compilation results

### Derivation Tab
- Complete grammar rules
- Rightmost derivation examples
- Parse tree visualizations
- Educational reference

---

## 📝 Example: First Program

In the Editor tab, type:
```c
int count;
count = 0;

do {
    count = count + 1;
} while (count < 10);
```

Then:
1. Click "Save"
2. Click "Compile"
3. Click "AST" to see the syntax tree
4. Check "Derivation" tab to see grammar

---

## 🆘 Troubleshooting

### "Python not found"
→ Install Python from https://www.python.org/downloads/  
→ Make sure to check "Add Python to PATH"

### "compiler.exe not found"
→ Build the compiler first with C++ compiler  
→ Or use pre-built compiler if available

### GUI won't start
→ Try running: `python gui.py` directly in command prompt  
→ Check for error messages

### Buttons don't work
→ Make sure you clicked "Save" first  
→ Check that input.txt exists

---

## 📋 File Structure

```
compiler_project/
├── gui.py                    ← Python GUI (NEW!)
├── run_gui.bat               ← Launcher script (NEW!)
├── compiler.exe              ← Built compiler (needed)
├── input.txt                 ← Your code
└── [other files]
```

---

## ✅ Quick Start Checklist

- [ ] Python 3.6+ installed (check with `python --version`)
- [ ] In project directory: `c:\Users\rolan\OneDrive\Desktop\compiler_project`
- [ ] Run: `python gui.py` or double-click `run_gui.bat`
- [ ] GUI window opens
- [ ] Start coding!

---

## 🎉 You're Ready!

The Python GUI is ready to use right now. No compilation needed - just Python!

**To start:** Double-click `run_gui.bat` or run `python gui.py`

Enjoy! 🚀
