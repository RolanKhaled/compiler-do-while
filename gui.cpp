#include <windows.h>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static constexpr int IDC_SOURCE_EDIT = 1001;
static constexpr int IDC_LOG_EDIT = 1002;
static constexpr int IDC_BUTTON_LOAD = 1101;
static constexpr int IDC_BUTTON_SAVE = 1102;
static constexpr int IDC_BUTTON_COMPILE = 1103;
static constexpr int IDC_BUTTON_AST = 1104;
static constexpr int IDC_BUTTON_SYMBOLS = 1105;
static constexpr int IDC_BUTTON_TAC = 1106;
static constexpr int IDC_BUTTON_OPT_TAC = 1107;
static constexpr int IDC_STATUS_LABEL = 1201;

static HWND hSourceEdit = nullptr;
static HWND hLogEdit = nullptr;
static HWND hStatusLabel = nullptr;

static std::wstring Utf8ToWide(const std::string& text) {
    if (text.empty()) {
        return {};
    }
    int size = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    if (size <= 0) {
        return {};
    }
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), size);
    return result;
}

static std::string WideToUtf8(const std::wstring& text) {
    if (text.empty()) {
        return {};
    }
    int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    if (size <= 0) {
        return {};
    }
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), size, nullptr, nullptr);
    return result;
}

static bool ReadFileUtf8(const std::wstring& path, std::string& outText) {
    std::ifstream input(path, std::ios::binary);
    if (!input.is_open()) {
        return false;
    }
    std::ostringstream buffer;
    buffer << input.rdbuf();
    outText = buffer.str();
    return true;
}

static bool WriteFileUtf8(const std::wstring& path, const std::string& text) {
    std::ofstream output(path, std::ios::binary);
    if (!output.is_open()) {
        return false;
    }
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

static void ShowFileContents(const std::wstring& path) {
    std::string content;
    if (!ReadFileUtf8(path, content)) {
        AppendLog(L"[Error] Cannot open file: " + path + L"\r\n");
        SetStatus(L"Failed to open file");
        return;
    }
    std::wstring text = Utf8ToWide(content);
    SetWindowTextW(hLogEdit, text.c_str());
    AppendLog(L"Displayed " + path + L"\r\n");
    SetStatus(L"Loaded " + path);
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
        AppendLog(L"[Error] Cannot create pipe for compiler output\r\n");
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
    si.hStdInput = nullptr;

    std::wstring command = L"cmd.exe /C \"compiler.exe\"";
    std::vector<wchar_t> commandBuffer(command.begin(), command.end());
    commandBuffer.push_back(L'\0');

    BOOL success = CreateProcessW(
        nullptr,
        commandBuffer.data(),
        nullptr,
        nullptr,
        TRUE,
        0,
        nullptr,
        nullptr,
        &si,
        &pi
    );

    CloseHandle(hWrite);

    if (!success) {
        AppendLog(L"[Error] Could not launch compiler.exe\r\n");
        SetStatus(L"Compiler launch failed");
        CloseHandle(hRead);
        return;
    }

    char buffer[256];
    DWORD bytesRead = 0;
    while (ReadFile(hRead, buffer, static_cast<DWORD>(sizeof(buffer) - 1), &bytesRead, nullptr) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        AppendLog(Utf8ToWide(std::string(buffer, bytesRead)));
    }

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD exitCode = 0;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    CloseHandle(hRead);

    AppendLog(L"Compiler finished with exit code " + std::to_wstring(exitCode) + L"\r\n");
    SetStatus(L"Compiler finished: exit code " + std::to_wstring(exitCode));
}

static void AdjustLayout(HWND hwnd) {
    RECT client;
    GetClientRect(hwnd, &client);
    int width = client.right - client.left;
    int height = client.bottom - client.top;
    int margin = 10;
    int buttonWidth = 140;
    int buttonHeight = 30;
    int buttonX = width - buttonWidth - margin;

    MoveWindow(hSourceEdit, margin, margin, width - buttonWidth - (2 * margin), height / 2 - margin * 2, TRUE);
    MoveWindow(hLogEdit, margin, height / 2, width - buttonWidth - (2 * margin), height / 2 - margin * 2, TRUE);
    MoveWindow(hStatusLabel, margin, height - 30 - margin, width - buttonWidth - (2 * margin), 30, TRUE);

    int top = margin;
    MoveWindow(GetDlgItem(hwnd, IDC_BUTTON_LOAD), buttonX, top, buttonWidth, buttonHeight, TRUE);
    top += buttonHeight + 8;
    MoveWindow(GetDlgItem(hwnd, IDC_BUTTON_SAVE), buttonX, top, buttonWidth, buttonHeight, TRUE);
    top += buttonHeight + 8;
    MoveWindow(GetDlgItem(hwnd, IDC_BUTTON_COMPILE), buttonX, top, buttonWidth, buttonHeight, TRUE);
    top += buttonHeight + 20;
    MoveWindow(GetDlgItem(hwnd, IDC_BUTTON_AST), buttonX, top, buttonWidth, buttonHeight, TRUE);
    top += buttonHeight + 8;
    MoveWindow(GetDlgItem(hwnd, IDC_BUTTON_SYMBOLS), buttonX, top, buttonWidth, buttonHeight, TRUE);
    top += buttonHeight + 8;
    MoveWindow(GetDlgItem(hwnd, IDC_BUTTON_TAC), buttonX, top, buttonWidth, buttonHeight, TRUE);
    top += buttonHeight + 8;
    MoveWindow(GetDlgItem(hwnd, IDC_BUTTON_OPT_TAC), buttonX, top, buttonWidth, buttonHeight, TRUE);
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            hSourceEdit = CreateWindowExW(
                WS_EX_CLIENTEDGE,
                L"EDIT",
                nullptr,
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_WANTRETURN,
                0, 0, 0, 0,
                hwnd,
                reinterpret_cast<HMENU>(IDC_SOURCE_EDIT),
                GetModuleHandleW(nullptr),
                nullptr
            );

            hLogEdit = CreateWindowExW(
                WS_EX_CLIENTEDGE,
                L"EDIT",
                nullptr,
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_READONLY,
                0, 0, 0, 0,
                hwnd,
                reinterpret_cast<HMENU>(IDC_LOG_EDIT),
                GetModuleHandleW(nullptr),
                nullptr
            );

            CreateWindowW(L"BUTTON", L"Load input.txt", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_LOAD), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Save input.txt", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_SAVE), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Compile", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_COMPILE), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Show AST", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_AST), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Show Symbol Table", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_SYMBOLS), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Show TAC", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_TAC), GetModuleHandleW(nullptr), nullptr);
            CreateWindowW(L"BUTTON", L"Show Optimized TAC", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_BUTTON_OPT_TAC), GetModuleHandleW(nullptr), nullptr);

            hStatusLabel = CreateWindowW(L"STATIC", L"Ready.", WS_CHILD | WS_VISIBLE | SS_LEFT,
                0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_STATUS_LABEL), GetModuleHandleW(nullptr), nullptr);

            LoadSourceFile();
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
                    break;
                case IDC_BUTTON_SYMBOLS:
                    ShowFileContents(L"symbol_table.txt");
                    break;
                case IDC_BUTTON_TAC:
                    ShowFileContents(L"output_tac.txt");
                    break;
                case IDC_BUTTON_OPT_TAC:
                    ShowFileContents(L"optimized_tac.txt");
                    break;
                default:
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
    const wchar_t CLASS_NAME[] = L"DoWhileCompilerGUI";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Do-While Compiler GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 900, 700,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hwnd) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}
