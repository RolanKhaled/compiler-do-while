# 🚨 QUICK FIX: g++ Not Found

You got this error because **g++ (MinGW) is not installed** on your system.

## ✅ Quick Solution (2 Minutes)

### Step 1: Download MinGW
Go to: https://winlibs.com/
- Download: "Releases" → Latest version with "posix"
- Click the download button (usually the first one)

### Step 2: Extract
- Right-click the downloaded ZIP
- Select "Extract All..."
- Extract to: **`C:\mingw64`**
- Wait for extraction to complete

### Step 3: Run the Build Script Again
Go back to PowerShell and run:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File "c:\Users\rolan\OneDrive\Desktop\compiler_project\INSTALL_AND_RUN.bat"
```

Or simply double-click: **`INSTALL_AND_RUN.bat`**

---

## 🎯 What This Does
1. Detects where your compiler is
2. Builds compiler.exe
3. Builds gui_enhanced.exe
4. Launches the GUI automatically

---

## 🆘 Still Not Working?

### Try This Instead (MSVC - Visual Studio)
If you have Visual Studio installed:

Open **Developer Command Prompt for Visual Studio** and run:
```batch
cd c:\Users\rolan\OneDrive\Desktop\compiler_project
cl.exe /std:c++latest /EHsc main.cpp lexer.cpp parser.cpp semantic.cpp tac.cpp optimizer.cpp /Fe:compiler.exe
cl.exe /std:c++latest /EHsc gui_enhanced.cpp user32.lib gdi32.lib shell32.lib /Fe:gui_enhanced.exe
gui_enhanced.exe
```

---

## 📋 Summary

| Issue | Solution |
|-------|----------|
| g++ not found | Install MinGW from winlibs.com |
| Not in PATH | Extract to C:\mingw64 |
| Don't want to install | Use Visual Studio (MSVC) instead |
| Still stuck | Try INSTALL_AND_RUN.bat |

---

## ⚡ Fastest Path Forward

1. **Download MinGW**: https://winlibs.com/ (1 minute)
2. **Extract to**: C:\mingw64 (1 minute)
3. **Double-click**: `INSTALL_AND_RUN.bat` in the project folder
4. **Enjoy**: GUI launches automatically!

Total time: ~5 minutes ⏱️

Let me know once you have MinGW installed and I can help you run it!
