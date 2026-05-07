#include "encryption_sim.h"
#include <windows.h>
#include <shlobj.h>
#include <string>
#include <thread>

void CreateDesktopWarning() {
    char desktop[MAX_PATH];
    SHGetFolderPathA(nullptr, CSIDL_DESKTOP, nullptr, 0, desktop);
    std::string path = std::string(desktop) + "\\README_POISON.txt";
    HANDLE hFile = CreateFileA(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    const char* text = "WARNING: Your system is locked by PhantomLock. Do not turn off the computer. Data encryption in progress.";
    DWORD written;
    WriteFile(hFile, text, static_cast<DWORD>(strlen(text)), &written, nullptr);
    CloseHandle(hFile);
}

void StartEncryptionSimulation() {
    CreateDesktopWarning();

    int width = 420;
    int height = 160;
    int x = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
    int y = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"STATIC", nullptr,
                                WS_POPUP | WS_BORDER, x, y, width, height, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    ShowWindow(hwnd, SW_SHOW);

    for (int p = 0; p <= 100; p++) {
        HDC hdc = GetDC(hwnd);
        RECT rect = {0, 0, width, height};
        HBRUSH brush = CreateSolidBrush(RGB(10, 10, 10));
        FillRect(hdc, &rect, brush);
        DeleteObject(brush);
        SetTextColor(hdc, RGB(0, 255, 0));
        SetBkMode(hdc, TRANSPARENT);
        HFONT font = CreateFontW(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, VARIABLE_PITCH, L"Consolas");
        HFONT oldFont = reinterpret_cast<HFONT>(SelectObject(hdc, font));
        std::wstring line = L"Encrypting files... " + std::to_wstring(p) + L"%";
        DrawTextW(hdc, line.c_str(), -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(hdc, oldFont);
        DeleteObject(font);
        ReleaseDC(hwnd, hdc);
        Sleep(70);
    }

    Sleep(1400);
    DestroyWindow(hwnd);
}
