#include <windows.h>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>

// Control IDs
enum {
    IDC_TAB = 1000,
    IDC_SOURCE_EDIT = 1001,
    IDC_LOG_EDIT = 1002,
    IDC_DERIVATION_TREE = 1003,
    IDC_BUTTON_LOAD = 1101,
    IDC_BUTTON_SAVE = 1102,
    IDC_BUTTON_COMPILE = 1103,
    IDC_BUTTON_AST = 1104,
    IDC_BUTTON_SYMBOLS = 1105,
    IDC_BUTTON_TAC = 1106,
    IDC_BUTTON_OPT_TAC = 1107,
    IDC_BUTTON_DERIVATION = 1108,
    IDC_STATUS_LABEL = 1201,
    IDC_TAB_EDITOR = 0,
    IDC_TAB_OUTPUT = 1,
    IDC_TAB_DERIVATION = 2
};

static HWND hSourceEdit = nullptr;
static HWND hLogEdit = nullptr;
static HWND hDerivationTree = nullptr;
static HWND hStatusLabel = nullptr;
static HWND hTab = nullptr;

static std::wstring Utf8ToWide(const std::string& text) {
    if (text.empty()) return {};
    int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    if (size <= 0) return {};
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), size);
    return result;
}

static std::string WideToUtf8(const std::wstring& text) {
    if (text.empty()) return {};
    int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    if (size <= 0) return {};
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), size, nullptr, nullptr);
    return result;
}

static bool ReadFileUtf8(const std::wstring& path, std::string& outText) {
    std::ifstream input(path, std::ios::binary);
    if (!input.is_open()) return false;
    std::ostringstream buffer;
    buffer << input.rdbuf();
    outText = buffer.str();
    return true;
}

static bool WriteFileUtf8(const std::wstring& path, const std::string& text) {
    std::ofstream output(path, std::ios::binary);
    if (!output.is_open()) return false;
    output << text;
    return true;
}

static void AppendLog(const std::wstring& message) {
    int length = GetWindowTextLengthW(hLogEdit);
    SendMessageW(hLogEdit, EM_SETSEL, length, length);
    SendMessageW(hLogEdit, EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(message.c_str()));
}

static void SetStatus(const std::wstring& message) {
    SetWindowTextW(hStatusLabel, message.c_str());
}

static void GenerateDerivationTree() {
    std::string derivationText =
        L"RIGHTMOST DERIVATION FOR DO-WHILE\n"
        L"==================================\n\n"
        L"Grammar Production:\n"
        L"Program       ::= Declarations Statements\n"
        L"Statements    ::= Statement | Statement Statements\n"
        L"Statement     ::= Assignment | DoWhile | Block\n"
        L"DoWhile       ::= 'do' Block 'while' '(' Condition ')' ';'\n"
        L"Block         ::= '{' Statements '}'\n"
        L"Condition     ::= Expression RelOp Expression\n"
        L"Expression    ::= Term | Expression '+' Term | Expression '-' Term\n"
        L"Term          ::= Factor | Term '*' Factor | Term '/' Factor\n"
        L"Factor        ::= Identifier | Number | '(' Expression ')'\n\n"
        L"RIGHTMOST DERIVATION TRACE:\n"
        L"===========================\n\n"
        L"1. Program\n"
        L"   => Declarations Statements\n"
        L"   => Declarations Statement\n"
        L"   => Declarations DoWhile\n"
        L"   => Declarations 'do' Block 'while' '(' Condition ')' ';'\n\n"
        L"2. Block Expansion:\n"
        L"   => Declarations 'do' '{' Statements '}' 'while' '(' Condition ')' ';'\n\n"
        L"3. Statements in Block (Rightmost):\n"
        L"   => Declarations 'do' '{' Statements Statement '}' 'while' '(' Condition ')' ';'\n"
        L"   => Declarations 'do' '{' Statement Assignment '}' 'while' '(' Condition ')' ';'\n\n"
        L"4. Assignment Statements:\n"
        L"   => Declarations 'do' '{' Assignment Assignment '}' 'while' '(' Condition ')' ';'\n"
        L"   => ... expand assignments to x = x + 1; y = y + x; ...\n\n"
        L"5. Condition Expansion:\n"
        L"   => Declarations 'do' '{' Assignments '}' 'while' '(' x < y ')' ';'\n"
        L"   => where x < y is: Identifier '<' Identifier\n\n"
        L"PARSE TREE (Rightmost)\n"
        L"======================\n\n"
        L"                Program\n"
        L"                   |\n"
        L"        ___________|___________\n"
        L"       |                       |\n"
        L"   Decl.                   DoWhile\n"
        L"    / \\                    /  |  \\\n"
        L"   int  x,y...          do  Block while (...)\n"
        L"                             /  \\\n"
        L"                            {  Stmts  }\n"
        L"                                / \\\n"
        L"                            Stmts  Stmts\n"
        L"                             |      |\n"
        L"                            Assign Assign\n"
        L"                             |       |\n"
        L"                         x=x+1   y=y+x\n\n"
        L"KEY OBSERVATIONS:\n"
        L"- DoWhile is a statement: do { block } while (condition);\n"
        L"- The block contains multiple statements parsed bottom-up\n"
        L"- Condition is a relational expression (left op right)\n"
        L"- Rightmost derivation processes the condition at the end\n";

    SetWindowTextW(hDerivationTree, Utf8ToWide(derivationText).c_str());
}

static void LoadSourceFile() {
    std::string content;
    if (!ReadFileUtf8(L"input.txt", content)) {
        AppendLog(L"[Error] Cannot open input.txt\r\n");
        SetStatus(L"Failed to load input.txt");
        return;
    }
    std::wstring text = Utf8ToWide(content);
    SetWindowTextW(hSourceEdit, text.c_str());
    AppendLog(L"Loaded input.txt\r\n");
    SetStatus(L"Source loaded");
}

static void SaveSourceFile() {
    int length = GetWindowTextLengthW(hSourceEdit);
    std::wstring wideText(length + 1, L'\0');
    GetWindowTextW(hSourceEdit, &wideText[0], length + 1);
    wideText.resize(length);
    std::string text = WideToUtf8(wideText);
    if (!WriteFileUtf8(L"input.txt", text)) {
        AppendLog(L"[Error] Cannot save input.txt\r\n");
        SetStatus(L"Failed to save input.txt");
        return;
    }
    AppendLog(L"Saved input.txt\r\n");
    SetStatus(L"Source saved");
}

static void ExecuteCompiler() {
    SaveSourceFile();
    AppendLog(L"Running compiler...\r\n");

    SECURITY_ATTRIBUTES sa;
    sa.nLength = sizeof(sa);
    sa.lpSecurityDescriptor = nullptr;
    sa.bInheritHandle = TRUE;

    HANDLE hRead = nullptr;
    HANDLE hWrite = nullptr;
    if (!CreatePipe(&hRead, &hWrite, &sa, 0)) {
        AppendLog(L"[Error] Cannot create pipe\r\n");
        SetStatus(L"Failed to start compiler");
        return;
    }
    SetHandleInformation(hRead, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = hWrite;
    si.hStdError = hWrite;

    std::wstring command = L"cmd.exe /C \"compiler.exe\"";
    std::vector<wchar_t> commandBuffer(command.begin(), command.end());
    commandBuffer.push_back(L'\0');

    BOOL success = CreateProcessW(nullptr, commandBuffer.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &si, &pi);
    CloseHandle(hWrite);

    if (!success) {
        AppendLog(L"[Error] Could not launch compiler.exe\r\n");
        SetStatus(L"Compiler launch failed");
        CloseHandle(hRead);
        return;
    }

    char buffer[256];
    DWORD bytesRead = 0;
    while (ReadFile(hRead, buffer, sizeof(buffer) - 1, &bytesRead, nullptr) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        AppendLog(Utf8ToWide(std::string(buffer, bytesRead)));
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD exitCode = 0;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(hRead);

    AppendLog(L"Compiler finished (exit code: " + std::to_wstring(exitCode) + L")\r\n");
    SetStatus(L"Compiler finished");
}

static void ShowFileContents(const std::wstring& path) {
    std::string content;
    if (!ReadFileUtf8(path, content)) {
        AppendLog(L"[Error] Cannot open: " + path + L"\r\n");
        return;
    }
    std::wstring text = Utf8ToWide(content);
    SetWindowTextW(hLogEdit, text.c_str());
    AppendLog(L"Loaded " + path + L"\r\n");
}

static void AdjustLayout(HWND hwnd) {
    RECT client;
    GetClientRect(hwnd, &client);
    int width = client.right - client.left;
    int height = client.bottom - client.top;

    RECT tabRect = {10, 10, width - 10, height - 50};
    MoveWindow(hTab, tabRect.left, tabRect.top, tabRect.right - tabRect.left, tabRect.bottom - tabRect.top, TRUE);

    RECT contentRect;
    GetClientRect(hTab, &contentRect);
    TabCtrl_AdjustRect(hTab, FALSE, &contentRect);
    
    contentRect.left += 10;
    contentRect.top += 10;
    contentRect.right -= 10;
    contentRect.bottom -= 10;

    int editHeight = (contentRect.bottom - contentRect.top) / 2;
    MoveWindow(hSourceEdit, contentRect.left, contentRect.top, contentRect.right - contentRect.left, editHeight, FALSE);
    MoveWindow(hLogEdit, contentRect.left, contentRect.top + editHeight, contentRect.right - contentRect.left, editHeight, FALSE);
    MoveWindow(hDerivationTree, contentRect.left, contentRect.top, contentRect.right - contentRect.left, contentRect.bottom - contentRect.top, FALSE);

    MoveWindow(hStatusLabel, 10, height - 35, width - 20, 25, TRUE);
    InvalidateRect(hwnd, nullptr, FALSE);
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            HFONT hFont = CreateFontW(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                      ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      DEFAULT_QUALITY, DEFAULT_PITCH | FF_MODERN, L"Courier New");

            hTab = CreateWindowW(WC_TABCONTROL, L"", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0,
                                hwnd, reinterpret_cast<HMENU>(IDC_TAB), GetModuleHandleW(nullptr), nullptr);
            SendMessageW(hTab, WM_SETFONT, reinterpret_cast<WPARAM>(hFont), FALSE);

            TCITEMW tie = {};
            tie.mask = TCIF_TEXT;
            tie.pszText = L"Editor";
            TabCtrl_InsertItem(hTab, 0, &tie);
            tie.pszText = L"Output";
            TabCtrl_InsertItem(hTab, 1, &tie);
            tie.pszText = L"Derivation";
            TabCtrl_InsertItem(hTab, 2, &tie);

            hSourceEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", nullptr,
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_WANTRETURN,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_SOURCE_EDIT), GetModuleHandleW(nullptr), nullptr);
            SendMessageW(hSourceEdit, WM_SETFONT, reinterpret_cast<WPARAM>(hFont), FALSE);

            hLogEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", nullptr,
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_READONLY,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_LOG_EDIT), GetModuleHandleW(nullptr), nullptr);
            SendMessageW(hLogEdit, WM_SETFONT, reinterpret_cast<WPARAM>(hFont), FALSE);

            hDerivationTree = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", nullptr,
                WS_CHILD | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_READONLY | ES_LEFT | ES_NOHIDESEL,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_DERIVATION_TREE), GetModuleHandleW(nullptr), nullptr);
            SendMessageW(hDerivationTree, WM_SETFONT, reinterpret_cast<WPARAM>(hFont), FALSE);

            CreateWindowW(L"BUTTON", L"Load", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0,
                         hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_LOAD), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Save", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0,
                         hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_SAVE), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Compile", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | BS_DEFPUSHBUTTON, 0, 0, 0, 0,
                         hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_COMPILE), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"AST", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0,
                         hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_AST), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Symbols", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0,
                         hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_SYMBOLS), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"TAC", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0,
                         hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_TAC), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Opt TAC", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0,
                         hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_OPT_TAC), GetModuleHandleW(nullptr), nullptr);

            hStatusLabel = CreateWindowW(L"STATIC", L"Ready", WS_CHILD | WS_VISIBLE | SS_SUNKEN,
                                        0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_STATUS_LABEL), GetModuleHandleW(nullptr), nullptr);

            LoadSourceFile();
            GenerateDerivationTree();
            AdjustLayout(hwnd);
            return 0;
        }

        case WM_NOTIFY: {
            LPNMHDR pnmhdr = reinterpret_cast<LPNMHDR>(lParam);
            if (pnmhdr->idFrom == IDC_TAB && pnmhdr->code == TCN_SELCHANGE) {
                int sel = TabCtrl_GetCurSel(hTab);
                ShowWindow(hSourceEdit, sel == 0 ? SW_SHOW : SW_HIDE);
                ShowWindow(hLogEdit, sel == 1 ? SW_SHOW : SW_HIDE);
                ShowWindow(hDerivationTree, sel == 2 ? SW_SHOW : SW_HIDE);
            }
            return 0;
        }

        case WM_SIZE: {
            AdjustLayout(hwnd);
            return 0;
        }

        case WM_COMMAND: {
            switch (LOWORD(wParam)) {
                case IDC_BUTTON_LOAD:
                    LoadSourceFile();
                    break;
                case IDC_BUTTON_SAVE:
                    SaveSourceFile();
                    break;
                case IDC_BUTTON_COMPILE:
                    ExecuteCompiler();
                    break;
                case IDC_BUTTON_AST:
                    ShowFileContents(L"ast.json");
                    TabCtrl_SetCurSel(hTab, 1);
                    SendMessageW(hwnd, WM_NOTIFY, IDC_TAB, reinterpret_cast<LPARAM>(nullptr));
                    break;
                case IDC_BUTTON_SYMBOLS:
                    ShowFileContents(L"symbol_table.txt");
                    TabCtrl_SetCurSel(hTab, 1);
                    SendMessageW(hwnd, WM_NOTIFY, IDC_TAB, reinterpret_cast<LPARAM>(nullptr));
                    break;
                case IDC_BUTTON_TAC:
                    ShowFileContents(L"output_tac.txt");
                    TabCtrl_SetCurSel(hTab, 1);
                    SendMessageW(hwnd, WM_NOTIFY, IDC_TAB, reinterpret_cast<LPARAM>(nullptr));
                    break;
                case IDC_BUTTON_OPT_TAC:
                    ShowFileContents(L"optimized_tac.txt");
                    TabCtrl_SetCurSel(hTab, 1);
                    SendMessageW(hwnd, WM_NOTIFY, IDC_TAB, reinterpret_cast<LPARAM>(nullptr));
                    break;
            }
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"DoWhileCompilerGUI_Enhanced";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(0, CLASS_NAME, L"Do-While Compiler - Rightmost Derivation",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1100, 750,
        nullptr, nullptr, hInstance, nullptr);

    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}
