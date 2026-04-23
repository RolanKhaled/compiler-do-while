#!/usr/bin/env python3
"""
Do-While Compiler GUI - Enhanced Edition
Features: Dark theme, syntax highlighting, line numbers, search, keyboard shortcuts,
          pipeline progress, token table, font zoom, copy-to-clipboard, auto-refresh
"""

import tkinter as tk
from tkinter import ttk, scrolledtext, messagebox, font as tkfont
import subprocess
import os
import json
import threading
import re

# ─── Color Palette ────────────────────────────────────────────────────────────
DARK   = "#1e1e2e"   # main background
PANEL  = "#2a2a3e"   # panel / tab background
CARD   = "#313145"   # card / text area background
BORDER = "#44445a"   # borders / separators
FG     = "#cdd6f4"   # primary text
FG2    = "#a6adc8"   # secondary text
ACCENT = "#89b4fa"   # blue accent
GREEN  = "#a6e3a1"
YELLOW = "#f9e2af"
RED    = "#f38ba8"
PURPLE = "#cba6f7"
CYAN   = "#89dceb"
ORANGE = "#fab387"

# Syntax highlight colours (editor)
SYN_KEYWORD  = "#cba6f7"
SYN_NUMBER   = "#fab387"
SYN_COMMENT  = "#6c7086"
SYN_STRING   = "#a6e3a1"
SYN_OPERATOR = "#89dceb"

KEYWORDS = {"int", "float", "do", "while", "if", "else", "return"}


# ─── Line-numbered Text Widget ────────────────────────────────────────────────
class LineNumberedText(tk.Frame):
    """A Text widget with a line-number gutter on the left."""

    def __init__(self, parent, **kwargs):
        super().__init__(parent, bg=DARK)
        self._font = kwargs.pop("font", ("Consolas", 11))

        self.line_numbers = tk.Text(
            self, width=4, padx=6, pady=4,
            font=self._font, bg=PANEL, fg=BORDER,
            state="disabled", relief="flat", bd=0,
            cursor="arrow", takefocus=False,
            selectbackground=PANEL, inactiveselectbackground=PANEL,
        )
        self.line_numbers.pack(side="left", fill="y")

        self.text = tk.Text(
            self, wrap="none", font=self._font,
            bg=CARD, fg=FG, insertbackground=ACCENT,
            selectbackground=ACCENT, selectforeground=DARK,
            relief="flat", bd=0, padx=8, pady=4,
            undo=True, **kwargs,
        )
        vsb = ttk.Scrollbar(self, orient="vertical",   command=self._on_vscroll)
        hsb = ttk.Scrollbar(self, orient="horizontal", command=self.text.xview)
        self.text.configure(yscrollcommand=vsb.set, xscrollcommand=hsb.set)

        vsb.pack(side="right",  fill="y")
        hsb.pack(side="bottom", fill="x")
        self.text.pack(side="left", fill="both", expand=True)

        self.text.bind("<KeyRelease>",      self._update)
        self.text.bind("<MouseWheel>",      self._update)
        self.text.bind("<Button-1>",        self._update)
        self.text.bind("<<Modified>>",      self._on_modified)
        self._highlight_job = None

    def _on_vscroll(self, *args):
        self.text.yview(*args)
        self._update()

    def _on_modified(self, _event=None):
        self._update()
        self.text.edit_modified(False)

    def _update(self, _event=None):
        self._update_line_numbers()
        self._schedule_highlight()

    def _update_line_numbers(self):
        self.line_numbers.config(state="normal")
        self.line_numbers.delete("1.0", "end")
        first = int(self.text.index("@0,0").split(".")[0])
        last  = int(self.text.index(f"@0,{self.text.winfo_height()}").split(".")[0])
        nums  = "\n".join(str(i) for i in range(first, last + 2))
        self.line_numbers.insert("1.0", nums)
        self.line_numbers.config(state="disabled")

    def _schedule_highlight(self):
        if self._highlight_job:
            self.after_cancel(self._highlight_job)
        self._highlight_job = self.after(120, self._apply_highlight)

    def _apply_highlight(self):
        t = self.text
        # Remove old tags
        for tag in ("kw", "num", "cmt", "str", "op"):
            t.tag_remove(tag, "1.0", "end")
        content = t.get("1.0", "end")
        # Keywords
        for kw in KEYWORDS:
            for m in re.finditer(rf"\b{kw}\b", content):
                s = f"1.0+{m.start()}c"
                e = f"1.0+{m.end()}c"
                t.tag_add("kw", s, e)
        # Numbers
        for m in re.finditer(r"\b\d+(\.\d+)?\b", content):
            t.tag_add("num", f"1.0+{m.start()}c", f"1.0+{m.end()}c")
        # Comments  //...
        for m in re.finditer(r"//[^\n]*", content):
            t.tag_add("cmt", f"1.0+{m.start()}c", f"1.0+{m.end()}c")
        # Operators
        for m in re.finditer(r"[+\-*/=<>!&|]+", content):
            t.tag_add("op", f"1.0+{m.start()}c", f"1.0+{m.end()}c")

        t.tag_config("kw",  foreground=SYN_KEYWORD)
        t.tag_config("num", foreground=SYN_NUMBER)
        t.tag_config("cmt", foreground=SYN_COMMENT, font=(self._font[0], self._font[1], "italic"))
        t.tag_config("op",  foreground=SYN_OPERATOR)

    # Proxy helpers so callers can use .get / .insert / .delete directly
    def get(self, *a, **kw):   return self.text.get(*a, **kw)
    def insert(self, *a, **kw): self.text.insert(*a, **kw); self._update()
    def delete(self, *a, **kw): self.text.delete(*a, **kw); self._update()
    def bind(self, *a, **kw):   return self.text.bind(*a, **kw)
    def config(self, **kw):     self.text.config(**kw)
    def configure(self, **kw):  self.text.configure(**kw)


# ─── Search Bar ───────────────────────────────────────────────────────────────
class SearchBar(tk.Frame):
    """Inline find bar that highlights matches in a Text widget."""

    def __init__(self, parent, target_text: tk.Text, **kwargs):
        super().__init__(parent, bg=PANEL, **kwargs)
        self._target = target_text
        self._matches = []
        self._idx = 0

        tk.Label(self, text="Find:", bg=PANEL, fg=FG2,
                 font=("Segoe UI", 9)).pack(side="left", padx=(8, 4))
        self._var = tk.StringVar()
        self._var.trace_add("write", lambda *_: self._search())
        entry = tk.Entry(self, textvariable=self._var, bg=CARD, fg=FG,
                         insertbackground=ACCENT, relief="flat",
                         font=("Consolas", 10), width=24)
        entry.pack(side="left", padx=4, pady=4)
        entry.bind("<Return>",       lambda _: self._next())
        entry.bind("<Shift-Return>", lambda _: self._prev())

        tk.Button(self, text="▲", command=self._prev,
                  bg=PANEL, fg=FG2, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 9)).pack(side="left")
        tk.Button(self, text="▼", command=self._next,
                  bg=PANEL, fg=FG2, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 9)).pack(side="left")

        self._count_lbl = tk.Label(self, text="", bg=PANEL, fg=FG2,
                                   font=("Segoe UI", 9), width=10)
        self._count_lbl.pack(side="left", padx=8)

        tk.Button(self, text="✕", command=self.hide,
                  bg=PANEL, fg=RED, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 9)).pack(side="right", padx=8)

        self._target.tag_config("search_hi",  background=YELLOW,  foreground=DARK)
        self._target.tag_config("search_cur", background=ORANGE,  foreground=DARK)

    def show(self):
        self.pack(fill="x")
        self._search()

    def hide(self):
        self._target.tag_remove("search_hi",  "1.0", "end")
        self._target.tag_remove("search_cur", "1.0", "end")
        self.pack_forget()

    def _search(self):
        t = self._target
        t.tag_remove("search_hi",  "1.0", "end")
        t.tag_remove("search_cur", "1.0", "end")
        self._matches = []
        query = self._var.get()
        if not query:
            self._count_lbl.config(text="")
            return
        start = "1.0"
        while True:
            pos = t.search(query, start, stopindex="end", nocase=True)
            if not pos:
                break
            end = f"{pos}+{len(query)}c"
            t.tag_add("search_hi", pos, end)
            self._matches.append(pos)
            start = end
        self._idx = 0
        self._highlight_current()

    def _highlight_current(self):
        t = self._target
        t.tag_remove("search_cur", "1.0", "end")
        if not self._matches:
            self._count_lbl.config(text="No results")
            return
        pos = self._matches[self._idx]
        end = f"{pos}+{len(self._var.get())}c"
        t.tag_add("search_cur", pos, end)
        t.see(pos)
        self._count_lbl.config(text=f"{self._idx+1}/{len(self._matches)}")

    def _next(self):
        if self._matches:
            self._idx = (self._idx + 1) % len(self._matches)
            self._highlight_current()

    def _prev(self):
        if self._matches:
            self._idx = (self._idx - 1) % len(self._matches)
            self._highlight_current()


# ─── Output Panel (reusable) ──────────────────────────────────────────────────
class OutputPanel(tk.Frame):
    """A read-only output area with toolbar: Copy, Clear, Search."""

    def __init__(self, parent, font_size=10, **kwargs):
        super().__init__(parent, bg=DARK, **kwargs)
        self._font_size = font_size

        # Toolbar
        bar = tk.Frame(self, bg=PANEL)
        bar.pack(fill="x")
        tk.Button(bar, text="📋 Copy", command=self._copy,
                  bg=PANEL, fg=FG2, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 9),
                  padx=10, pady=4).pack(side="left")
        tk.Button(bar, text="🗑 Clear", command=self._clear,
                  bg=PANEL, fg=FG2, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 9),
                  padx=10, pady=4).pack(side="left")
        tk.Button(bar, text="🔍 Find  Ctrl+F", command=self._toggle_search,
                  bg=PANEL, fg=FG2, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 9),
                  padx=10, pady=4).pack(side="left")

        # Search bar (hidden by default)
        self._text_widget_ref = None  # set after text is created

        # Text area
        self.text = tk.Text(
            self, wrap="none", font=("Consolas", font_size),
            bg=CARD, fg=FG, relief="flat", bd=0,
            padx=10, pady=6, state="disabled",
            selectbackground=ACCENT, selectforeground=DARK,
        )
        vsb = ttk.Scrollbar(self, orient="vertical",   command=self.text.yview)
        hsb = ttk.Scrollbar(self, orient="horizontal", command=self.text.xview)
        self.text.configure(yscrollcommand=vsb.set, xscrollcommand=hsb.set)
        vsb.pack(side="right",  fill="y")
        hsb.pack(side="bottom", fill="x")
        self.text.pack(fill="both", expand=True)

        self._search_bar = SearchBar(self, self.text)
        # Re-pack search bar above text (insert before text)
        self._search_bar.pack_forget()
        self._search_bar_visible = False

        self.text.bind("<Control-f>", lambda _: self._toggle_search())
        self.text.bind("<Escape>",    lambda _: self._search_bar.hide())

    def _toggle_search(self):
        if self._search_bar_visible:
            self._search_bar.hide()
            self._search_bar_visible = False
        else:
            # Place search bar between toolbar and text
            self._search_bar.pack(fill="x", before=self.text)
            self._search_bar_visible = True
            self._search_bar.show()

    def set_content(self, content: str):
        self.text.config(state="normal")
        self.text.delete("1.0", "end")
        self.text.insert("1.0", content)
        self.text.config(state="disabled")

    def get_content(self) -> str:
        return self.text.get("1.0", "end-1c")

    def _copy(self):
        content = self.get_content()
        self.clipboard_clear()
        self.clipboard_append(content)

    def _clear(self):
        self.text.config(state="normal")
        self.text.delete("1.0", "end")
        self.text.config(state="disabled")

    def apply_token_colors(self):
        """Color-code token output lines by token type."""
        t = self.text
        t.config(state="normal")
        for tag, color in [("tok_kw", PURPLE), ("tok_id", ACCENT),
                           ("tok_num", ORANGE), ("tok_op", CYAN),
                           ("tok_punc", FG2), ("tok_err", RED)]:
            t.tag_config(tag, foreground=color)

        for i, line in enumerate(t.get("1.0", "end").splitlines(), 1):
            tag = None
            if "Keyword"     in line: tag = "tok_kw"
            elif "Identifier" in line: tag = "tok_id"
            elif "Number"     in line: tag = "tok_num"
            elif "Operator"   in line: tag = "tok_op"
            elif "Punctuation" in line: tag = "tok_punc"
            elif "ERROR"      in line: tag = "tok_err"
            if tag:
                t.tag_add(tag, f"{i}.0", f"{i}.end")
        t.config(state="disabled")


# ─── Pipeline Progress Bar ────────────────────────────────────────────────────
class PipelineBar(tk.Frame):
    """Visual indicator showing which compilation phases have completed."""

    PHASES = ["Lex", "Parse", "Semantic", "TAC", "Optimize"]

    def __init__(self, parent, **kwargs):
        super().__init__(parent, bg=PANEL, **kwargs)
        self._labels = {}
        for i, phase in enumerate(self.PHASES):
            if i > 0:
                tk.Label(self, text="→", bg=PANEL, fg=BORDER,
                         font=("Segoe UI", 9)).pack(side="left", padx=2)
            lbl = tk.Label(self, text=phase, bg=PANEL, fg=FG2,
                           font=("Segoe UI", 9), padx=8, pady=4,
                           relief="flat")
            lbl.pack(side="left")
            self._labels[phase] = lbl

    def set_phase(self, phase: str, state: str):
        """state: 'done' | 'error' | 'pending'"""
        lbl = self._labels.get(phase)
        if not lbl:
            return
        colors = {"done": (GREEN, DARK), "error": (RED, DARK), "pending": (FG2, PANEL)}
        bg, fg = colors.get(state, (FG2, PANEL))
        lbl.config(bg=bg, fg=fg)

    def reset(self):
        for phase in self.PHASES:
            self.set_phase(phase, "pending")

    def mark_all_done(self):
        for phase in self.PHASES:
            self.set_phase(phase, "done")


# ─── Main Application ─────────────────────────────────────────────────────────
class CompilerGUI:
    def __init__(self, root: tk.Tk):
        self.root = root
        self.root.title("Do-While Compiler — Enhanced GUI")
        self.root.geometry("1500x880")
        self.root.minsize(1100, 650)
        self.root.configure(bg=DARK)

        self._font_size = 11
        self._compiler_ok = os.path.exists("compiler.exe")

        self._apply_theme()
        self._build_ui()
        self.load_source_file()

    # ── Theme ──────────────────────────────────────────────────────────────────
    def _apply_theme(self):
        style = ttk.Style(self.root)
        try:
            style.theme_use("clam")
        except Exception:
            pass

        style.configure(".",              background=DARK,  foreground=FG)
        style.configure("TFrame",         background=DARK)
        style.configure("TLabel",         background=DARK,  foreground=FG,
                        font=("Segoe UI", 9))
        style.configure("TNotebook",      background=PANEL, tabmargins=[0, 0, 0, 0])
        style.configure("TNotebook.Tab",  background=PANEL, foreground=FG2,
                        padding=[16, 8],  font=("Segoe UI", 9, "bold"))
        style.map("TNotebook.Tab",
                  background=[("selected", ACCENT), ("active", BORDER)],
                  foreground=[("selected", DARK),   ("active", FG)])
        style.configure("TScrollbar",     background=BORDER, troughcolor=PANEL,
                        arrowcolor=FG2,   relief="flat")
        style.configure("TButton",        background=PANEL,  foreground=FG,
                        font=("Segoe UI", 9), relief="flat", padding=6)
        style.map("TButton",
                  background=[("active", BORDER)],
                  foreground=[("active", FG)])
        style.configure("Compile.TButton", background=ACCENT, foreground=DARK,
                        font=("Segoe UI", 10, "bold"), padding=10)
        style.map("Compile.TButton",
                  background=[("active", "#74a8f0")],
                  foreground=[("active", DARK)])
        style.configure("TSeparator",     background=BORDER)

    # ── UI Construction ────────────────────────────────────────────────────────
    def _build_ui(self):
        # ── Header bar ──
        header = tk.Frame(self.root, bg=PANEL, height=48)
        header.pack(fill="x")
        header.pack_propagate(False)

        tk.Label(header, text="⚙  Do-While Compiler", bg=PANEL, fg=ACCENT,
                 font=("Segoe UI", 13, "bold")).pack(side="left", padx=16)

        # Compiler status badge
        badge_text = "● compiler.exe ready" if self._compiler_ok else "● demo mode"
        badge_color = GREEN if self._compiler_ok else YELLOW
        tk.Label(header, text=badge_text, bg=PANEL, fg=badge_color,
                 font=("Segoe UI", 9)).pack(side="left", padx=12)

        # Font zoom controls
        zoom_frame = tk.Frame(header, bg=PANEL)
        zoom_frame.pack(side="right", padx=12)
        tk.Label(zoom_frame, text="Font:", bg=PANEL, fg=FG2,
                 font=("Segoe UI", 9)).pack(side="left")
        tk.Button(zoom_frame, text="A−", command=self._zoom_out,
                  bg=PANEL, fg=FG2, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 10),
                  padx=6).pack(side="left")
        tk.Button(zoom_frame, text="A+", command=self._zoom_in,
                  bg=PANEL, fg=FG2, relief="flat", bd=0,
                  activebackground=BORDER, font=("Segoe UI", 10),
                  padx=6).pack(side="left")

        # ── Pipeline bar ──
        self.pipeline = PipelineBar(self.root)
        self.pipeline.pack(fill="x", padx=0)

        # ── Notebook ──
        self.notebook = ttk.Notebook(self.root)
        self.notebook.pack(fill="both", expand=True, padx=6, pady=(4, 0))

        self._create_source_tab()
        self._create_tokens_tab()
        self._create_derivation_tab()
        self._create_ast_tab()
        self._create_symbols_tab()
        self._create_tac_tab()
        self._create_optimized_tab()
        self._create_target_tab()
        self._create_errors_tab()

        # ── Status bar ──
        self.status_var = tk.StringVar(value="✓  Ready")
        status_bar = tk.Frame(self.root, bg=PANEL, height=26)
        status_bar.pack(fill="x", side="bottom")
        status_bar.pack_propagate(False)
        tk.Label(status_bar, textvariable=self.status_var,
                 bg=PANEL, fg=FG2, font=("Segoe UI", 9),
                 anchor="w", padx=12).pack(fill="both", expand=True)

        # ── Global keyboard shortcuts ──
        self.root.bind("<Control-s>",      lambda _: self.save_source_file())
        self.root.bind("<Control-Return>", lambda _: self.compile_all())
        self.root.bind("<F5>",             lambda _: self.compile_all())

    # ── Tab helpers ────────────────────────────────────────────────────────────
    def _tab_frame(self, title: str, icon: str = "") -> tk.Frame:
        outer = tk.Frame(self.notebook, bg=DARK)
        self.notebook.add(outer, text=f"{icon}  {title}" if icon else title)
        # Section header
        hdr = tk.Frame(outer, bg=PANEL)
        hdr.pack(fill="x")
        tk.Label(hdr, text=f"{icon}  {title}" if icon else title,
                 bg=PANEL, fg=FG, font=("Segoe UI", 11, "bold"),
                 padx=14, pady=8).pack(side="left")
        return outer

    def _output_panel(self, parent, font_size=10) -> OutputPanel:
        panel = OutputPanel(parent, font_size=font_size)
        panel.pack(fill="both", expand=True, padx=6, pady=6)
        return panel

    # ── Tab 1: Source Code ─────────────────────────────────────────────────────
    def _create_source_tab(self):
        outer = self._tab_frame("Source Code", "①")

        # Toolbar
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)

        def btn(text, cmd, style=None):
            if style == "compile":
                b = ttk.Button(bar, text=text, command=cmd, style="Compile.TButton")
            else:
                b = tk.Button(bar, text=text, command=cmd,
                              bg=PANEL, fg=FG2, relief="flat", bd=0,
                              activebackground=BORDER, font=("Segoe UI", 9),
                              padx=10, pady=5)
            b.pack(side="left", padx=4)
            return b

        btn("📂 Load",  self.load_source_file)
        btn("💾 Save  Ctrl+S", self.save_source_file)
        tk.Frame(bar, bg=BORDER, width=1).pack(side="left", fill="y", padx=8, pady=4)
        btn("▶  Compile All   F5", self.compile_all, style="compile")
        tk.Frame(bar, bg=BORDER, width=1).pack(side="left", fill="y", padx=8, pady=4)
        btn("🗑 Clear", self._clear_source)

        # Hint label
        tk.Label(bar, text="Ctrl+Enter or F5 to compile",
                 bg=PANEL, fg=BORDER, font=("Segoe UI", 8)).pack(side="right", padx=12)

        # Editor
        editor_frame = tk.Frame(outer, bg=DARK)
        editor_frame.pack(fill="both", expand=True, padx=6, pady=(0, 6))

        self.source_editor = LineNumberedText(editor_frame, font=("Consolas", self._font_size))
        self.source_editor.pack(fill="both", expand=True)

    # ── Tab 2: Tokens ──────────────────────────────────────────────────────────
    def _create_tokens_tab(self):
        outer = self._tab_frame("Tokens", "②")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="🔍 Show Tokens", command=self.show_tokens,
                  bg=ACCENT, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.tokens_panel = self._output_panel(outer, font_size=10)

    # ── Tab 3: Derivation ──────────────────────────────────────────────────────
    def _create_derivation_tab(self):
        outer = self._tab_frame("Derivation", "③")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="📋 Show Grammar & Derivation", command=self.show_derivation,
                  bg=ACCENT, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.derivation_panel = self._output_panel(outer, font_size=10)

    # ── Tab 4: AST ─────────────────────────────────────────────────────────────
    def _create_ast_tab(self):
        outer = self._tab_frame("AST", "④")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="🌳 Show AST", command=self.show_ast,
                  bg=ACCENT, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.ast_panel = self._output_panel(outer, font_size=10)

    # ── Tab 5: Symbol Table ────────────────────────────────────────────────────
    def _create_symbols_tab(self):
        outer = self._tab_frame("Symbol Table", "⑤")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="📊 Show Symbol Table", command=self.show_symbols,
                  bg=ACCENT, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.symbols_panel = self._output_panel(outer, font_size=10)

    # ── Tab 6: TAC ─────────────────────────────────────────────────────────────
    def _create_tac_tab(self):
        outer = self._tab_frame("TAC", "⑥")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="⚙  Show TAC", command=self.show_tac,
                  bg=ACCENT, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.tac_panel = self._output_panel(outer, font_size=10)

    # ── Tab 7: Optimized TAC ───────────────────────────────────────────────────
    def _create_optimized_tab(self):
        outer = self._tab_frame("Optimized TAC", "⑦")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="⚡ Show Optimized TAC", command=self.show_optimized,
                  bg=ACCENT, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.optimized_panel = self._output_panel(outer, font_size=10)

    # ── Tab 8: Target Code ─────────────────────────────────────────────────────
    def _create_target_tab(self):
        outer = self._tab_frame("Target Code", "⑧")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="📝 Show Target Code", command=self._show_target,
                  bg=ACCENT, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.target_panel = self._output_panel(outer, font_size=10)
        self.target_panel.set_content(
            "TARGET CODE GENERATION\n"
            "═══════════════════════\n\n"
            "Not yet implemented in this compiler.\n\n"
            "This phase would translate optimized TAC → assembly / machine code.\n\n"
            "Example mapping:\n"
            "  TAC:  t1 = x + 1\n"
            "  x86:  mov eax, [x]\n"
            "        add eax, 1\n"
            "        mov [t1], eax\n"
        )

    # ── Tab 9: Errors ──────────────────────────────────────────────────────────
    def _create_errors_tab(self):
        outer = self._tab_frame("Errors & Warnings", "⑨")
        bar = tk.Frame(outer, bg=PANEL)
        bar.pack(fill="x", padx=6, pady=4)
        tk.Button(bar, text="❌ Check Errors", command=self.check_errors,
                  bg=RED, fg=DARK, relief="flat", bd=0,
                  font=("Segoe UI", 9, "bold"), padx=12, pady=5).pack(side="left", padx=4)
        self.errors_panel = OutputPanel(outer, font_size=10)
        self.errors_panel.text.config(fg=RED)
        self.errors_panel.pack(fill="both", expand=True, padx=6, pady=6)


    # ── Font Zoom ──────────────────────────────────────────────────────────────
    def _zoom_in(self):
        self._font_size = min(self._font_size + 1, 22)
        self._apply_font_size()

    def _zoom_out(self):
        self._font_size = max(self._font_size - 1, 8)
        self._apply_font_size()

    def _apply_font_size(self):
        f = ("Consolas", self._font_size)
        self.source_editor.text.config(font=f)
        self.source_editor.line_numbers.config(font=f)
        self.source_editor._font = f
        for panel in [self.tokens_panel, self.derivation_panel, self.ast_panel,
                      self.symbols_panel, self.tac_panel, self.optimized_panel,
                      self.target_panel, self.errors_panel]:
            panel.text.config(font=f)

    # ── File I/O ───────────────────────────────────────────────────────────────
    def load_source_file(self):
        default = (
            "int x, y;\n"
            "float z;\n"
            "x = 0;\n"
            "y = 5;\n"
            "z = 2.5;\n\n"
            "do {\n"
            "    x = x + 1;\n"
            "    y = y + x;\n"
            "} while (x < y);\n"
        )
        try:
            if os.path.exists("input.txt"):
                with open("input.txt", "r", encoding="utf-8") as f:
                    content = f.read()
            else:
                content = default
                with open("input.txt", "w", encoding="utf-8") as f:
                    f.write(content)
            self.source_editor.delete("1.0", "end")
            self.source_editor.insert("1.0", content)
            self._set_status("✓  Source loaded", GREEN)
        except Exception as e:
            self._set_status(f"✗  Load error: {e}", RED)

    def save_source_file(self):
        try:
            content = self.source_editor.get("1.0", "end-1c")
            with open("input.txt", "w", encoding="utf-8") as f:
                f.write(content)
            self._set_status("✓  Saved  input.txt", GREEN)
        except Exception as e:
            self._set_status(f"✗  Save error: {e}", RED)

    def _clear_source(self):
        self.source_editor.delete("1.0", "end")
        self._set_status("Editor cleared", FG2)

    # ── Compilation ────────────────────────────────────────────────────────────
    def compile_all(self):
        self.save_source_file()
        self.pipeline.reset()
        self._set_status("⏳  Compiling…", YELLOW)
        # Run in background thread so UI stays responsive
        threading.Thread(target=self._run_compiler, daemon=True).start()

    def _run_compiler(self):
        try:
            result = subprocess.run(
                ["compiler.exe"], capture_output=True, text=True, timeout=15
            )
            if result.returncode == 0:
                self.root.after(0, self._on_compile_success)
            else:
                msg = result.stderr or result.stdout or "Unknown error"
                self.root.after(0, lambda: self._on_compile_error(msg))
        except FileNotFoundError:
            self.root.after(0, self._on_compiler_missing)
        except subprocess.TimeoutExpired:
            self.root.after(0, lambda: self._on_compile_error("Compiler timed out after 15 s"))
        except Exception as e:
            self.root.after(0, lambda: self._on_compile_error(str(e)))

    def _on_compile_success(self):
        self.pipeline.mark_all_done()
        self._set_status("✓  Compilation successful", GREEN)
        self.show_tokens()
        self.show_ast()
        self.show_symbols()
        self.show_tac()
        self.show_optimized()

    def _on_compile_error(self, msg: str):
        self.pipeline.set_phase("Lex", "error")
        self._set_status("✗  Compilation failed", RED)
        self.errors_panel.set_content(f"COMPILATION ERROR\n{'═'*40}\n\n{msg}")
        self.notebook.select(8)  # jump to errors tab

    def _on_compiler_missing(self):
        self._set_status("⚠  compiler.exe not found — demo mode", YELLOW)
        self._show_demo_outputs()

    # ── Individual Phase Displays ──────────────────────────────────────────────
    def show_tokens(self):
        content = self._read_file("tokens.txt", "(Compile first to generate tokens)")
        self.tokens_panel.set_content(content)
        self.tokens_panel.apply_token_colors()
        self.pipeline.set_phase("Lex", "done")
        self._set_status("✓  Tokens displayed", GREEN)

    def show_derivation(self):
        self.derivation_panel.set_content(self._derivation_text())
        self._set_status("✓  Derivation displayed", GREEN)

    def show_ast(self):
        raw = self._read_file("ast.json", "(Compile first to generate AST)")
        try:
            raw = json.dumps(json.loads(raw), indent=2)
        except Exception:
            pass
        self.ast_panel.set_content(raw)
        self.pipeline.set_phase("Parse", "done")
        self._set_status("✓  AST displayed", GREEN)

    def show_symbols(self):
        content = self._read_file("symbol_table.txt", "(Compile first to generate symbol table)")
        self.symbols_panel.set_content(content)
        self.pipeline.set_phase("Semantic", "done")
        self._set_status("✓  Symbol table displayed", GREEN)

    def show_tac(self):
        content = self._read_file("output_tac.txt", "(Compile first to generate TAC)")
        self.tac_panel.set_content(content)
        self.pipeline.set_phase("TAC", "done")
        self._set_status("✓  TAC displayed", GREEN)

    def show_optimized(self):
        content = self._read_file("optimized_tac.txt", "(Compile first to generate optimized TAC)")
        self.optimized_panel.set_content(content)
        self.pipeline.set_phase("Optimize", "done")
        self._set_status("✓  Optimized TAC displayed", GREEN)

    def _show_target(self):
        # Target code generation not implemented; show placeholder
        self._set_status("ℹ  Target code generation not yet implemented", YELLOW)

    def check_errors(self):
        self.save_source_file()
        try:
            result = subprocess.run(
                ["compiler.exe"], capture_output=True, text=True, timeout=10
            )
            if result.returncode == 0:
                self.errors_panel.set_content(
                    "✓  NO ERRORS\n\nCompilation completed successfully.\nAll phases passed."
                )
                self.errors_panel.text.config(fg=GREEN)
            else:
                self.errors_panel.set_content(
                    f"✗  ERRORS FOUND\n{'═'*40}\n\n{result.stderr}"
                )
                self.errors_panel.text.config(fg=RED)
        except FileNotFoundError:
            self.errors_panel.set_content(
                "⚠  compiler.exe not found.\n\nRunning basic syntax check…\n\n"
                + self._basic_syntax_check()
            )
            self.errors_panel.text.config(fg=YELLOW)
        self._set_status("✓  Error check complete", GREEN)

    # ── Helpers ────────────────────────────────────────────────────────────────
    def _read_file(self, filename: str, fallback: str) -> str:
        if os.path.exists(filename):
            try:
                with open(filename, "r", encoding="utf-8") as f:
                    return f.read()
            except Exception as e:
                return f"Error reading {filename}: {e}"
        return fallback

    def _set_status(self, msg: str, color: str = FG2):
        self.status_var.set(msg)
        # Find the status label and update its colour
        for widget in self.root.winfo_children():
            if isinstance(widget, tk.Frame) and widget.winfo_height() <= 30:
                for child in widget.winfo_children():
                    if isinstance(child, tk.Label):
                        child.config(fg=color)

    def _basic_syntax_check(self) -> str:
        src = self.source_editor.get("1.0", "end-1c")
        issues = []
        if src.count("{") != src.count("}"):
            issues.append("✗  Mismatched braces { }")
        if src.count("(") != src.count(")"):
            issues.append("✗  Mismatched parentheses ( )")
        if "do" in src and "while" not in src:
            issues.append("✗  'do' without matching 'while'")
        return "\n".join(issues) if issues else "✓  Basic syntax looks OK"

    def _show_demo_outputs(self):
        self.tokens_panel.set_content(DEMO_TOKENS)
        self.tokens_panel.apply_token_colors()
        self.ast_panel.set_content(DEMO_AST)
        self.symbols_panel.set_content(DEMO_SYMBOLS)
        self.tac_panel.set_content(DEMO_TAC)
        self.optimized_panel.set_content(DEMO_OPTIMIZED)
        self.pipeline.mark_all_done()

    @staticmethod
    def _derivation_text() -> str:
        return DERIVATION_CONTENT


# ─── Static Content ───────────────────────────────────────────────────────────
DERIVATION_CONTENT = """\
GRAMMAR & RIGHTMOST DERIVATION
════════════════════════════════════════════════════════════

CONTEXT-FREE GRAMMAR  (Do-While language)
──────────────────────────────────────────
Program       →  Declarations Statements
Declarations  →  Declaration | Declaration Declarations
Declaration   →  Type Identifiers ;
Type          →  int | float
Identifiers   →  Identifier | Identifier , Identifiers
Statements    →  Statement | Statement Statements
Statement     →  Assignment | DoWhile | Block
Assignment    →  Identifier = Expression ;
DoWhile       →  do Block while ( Condition ) ;
Block         →  { Statements }
Condition     →  Expression RelOp Expression
Expression    →  Term | Expression + Term | Expression - Term
Term          →  Factor | Term * Factor | Term / Factor
Factor        →  Identifier | Number | ( Expression )
RelOp         →  < | > | <= | >= | == | !=


RIGHTMOST DERIVATION EXAMPLE
──────────────────────────────────────────
Input:
  int x;
  x = 5;
  do { x = x + 1; } while (x < 10);

Step 1:  Program
         ⟹  Declarations Statements

Step 2:  Declarations
         ⟹  Declaration
         ⟹  Type Identifiers ;
         ⟹  int x ;

Step 3:  Statements
         ⟹  Statement Statements
         ⟹  Assignment Statements
         ⟹  x = 5 ; Statement
         ⟹  x = 5 ; DoWhile
         ⟹  x = 5 ; do Block while ( Condition ) ;

Step 4:  Block
         ⟹  { Statements }
         ⟹  { x = x + 1 ; }

Step 5:  Condition
         ⟹  Expression RelOp Number
         ⟹  x < 10

✓  Full derivation complete!


PARSE TREE
──────────────────────────────────────────
                      Program
                    /         \\
              Declarations   Statements
                 |              /    \\
             Declaration   Assign   DoWhile
              / | \\           |      / | | \\
           Type Id ;         x=5  do Block while Cond
           int x                   / \\         /  \\
                               { Stmt }       x   < 10
                                  |
                               x = x + 1 ;


BOTTOM-UP PARSING (LR)
──────────────────────────────────────────
Process: Shift → Reduce

  1. Read tokens: int, x, ;
  2. Shift until a handle is found
  3. Reduce by the matching grammar rule
  4. Repeat until the start symbol (Program) is reached

This is the reverse of the rightmost derivation shown above.
"""

DEMO_TOKENS = """\
TOKENS  (Lexical Analysis — demo)
════════════════════════════════════

 [1]  Keyword      "int"
 [2]  Identifier   "x"
 [3]  Punctuation  ","
 [4]  Identifier   "y"
 [5]  Punctuation  ";"
 [6]  Keyword      "float"
 [7]  Identifier   "z"
 [8]  Punctuation  ";"
 [9]  Identifier   "x"
[10]  Operator     "="
[11]  Number       "0"
[12]  Punctuation  ";"
[13]  Identifier   "y"
[14]  Operator     "="
[15]  Number       "5"
[16]  Punctuation  ";"
[17]  Identifier   "z"
[18]  Operator     "="
[19]  Number       "2.5"
[20]  Punctuation  ";"
[21]  Keyword      "do"
[22]  Punctuation  "{"
[23]  Identifier   "x"
[24]  Operator     "="
[25]  Identifier   "x"
[26]  Operator     "+"
[27]  Number       "1"
[28]  Punctuation  ";"
[29]  Identifier   "y"
[30]  Operator     "="
[31]  Identifier   "y"
[32]  Operator     "+"
[33]  Identifier   "x"
[34]  Punctuation  ";"
[35]  Punctuation  "}"
[36]  Keyword      "while"
[37]  Punctuation  "("
[38]  Identifier   "x"
[39]  Operator     "<"
[40]  Identifier   "y"
[41]  Punctuation  ")"
[42]  Punctuation  ";"
"""

DEMO_AST = """\
{
  "node": "Program",
  "declarations": [
    { "node": "Declaration", "type": "int",   "identifiers": ["x", "y"] },
    { "node": "Declaration", "type": "float", "identifiers": ["z"] }
  ],
  "statements": [
    { "node": "Assignment", "target": "x",
      "expression": { "node": "Number", "value": "0", "type": "int" } },
    { "node": "Assignment", "target": "y",
      "expression": { "node": "Number", "value": "5", "type": "int" } },
    { "node": "Assignment", "target": "z",
      "expression": { "node": "Number", "value": "2.5", "type": "float" } },
    { "node": "DoWhile",
      "body": {
        "node": "Block",
        "statements": [
          { "node": "Assignment", "target": "x",
            "expression": { "node": "BinaryExpr", "op": "+",
              "left":  { "node": "Identifier", "name": "x" },
              "right": { "node": "Number", "value": "1" } } },
          { "node": "Assignment", "target": "y",
            "expression": { "node": "BinaryExpr", "op": "+",
              "left":  { "node": "Identifier", "name": "y" },
              "right": { "node": "Identifier", "name": "x" } } }
        ]
      },
      "condition": { "node": "Condition", "op": "<",
        "left":  { "node": "Identifier", "name": "x" },
        "right": { "node": "Identifier", "name": "y" } }
    }
  ]
}
"""

DEMO_SYMBOLS = """\
SYMBOL TABLE  (Semantic Analysis — demo)
════════════════════════════════════════

  Name  │  Type   │  Line  │  Initialized
  ──────┼─────────┼────────┼─────────────
  x     │  int    │   1    │  yes
  y     │  int    │   1    │  yes
  z     │  float  │   2    │  yes
"""

DEMO_TAC = """\
THREE-ADDRESS CODE  (demo)
════════════════════════════════════

  [1]   t0 = 0
  [2]   x  = t0
  [3]   t1 = 5
  [4]   y  = t1
  [5]   t2 = 2.5
  [6]   z  = t2
  [7]   L0:
  [8]   t3 = x + 1
  [9]   x  = t3
  [10]  t4 = y + x
  [11]  y  = t4
  [12]  t5 = x < y
  [13]  if_true t5 goto L0
  [14]  L1:
"""

DEMO_OPTIMIZED = """\
OPTIMIZED TAC  (demo)
════════════════════════════════════

  [1]  x = 0
  [2]  y = 5
  [3]  z = 2.5
  [4]  L0:
  [5]  x = x + 1
  [6]  y = y + x
  [7]  if (x < y) goto L0
  [8]  L1:

OPTIMIZATIONS APPLIED:
  ✓  Copy propagation      (t0→0, t1→5, t2→2.5)
  ✓  Dead code elimination (t0, t1, t2 removed)
  ✓  Constant folding
  ✓  Common subexpression elimination
"""

# ─── Entry Point ──────────────────────────────────────────────────────────────
if __name__ == "__main__":
    root = tk.Tk()
    app = CompilerGUI(root)
    root.mainloop()
