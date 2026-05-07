#include "lock_screen.h"
#include <windows.h>
#include <string>
#include <thread>

LRESULT CALLBACK LockScreenWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rect;
            GetClientRect(hwnd, &rect);
            HBRUSH brush = CreateSolidBrush(RGB(20, 0, 0));
            FillRect(hdc, &rect, brush);
            DeleteObject(brush);

            SetTextColor(hdc, RGB(255, 30, 30));
            SetBkMode(hdc, TRANSPARENT);
            HFONT font = CreateFontW(72, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      CLEARTYPE_QUALITY, VARIABLE_PITCH, L"Segoe UI");
            HFONT oldFont = reinterpret_cast<HFONT>(SelectObject(hdc, font));
            DrawTextW(hdc, L"SYSTEM LOCKED", -1, &rect, DT_CENTER | DT_TOP | DT_SINGLELINE);
            SelectObject(hdc, oldFont);
            DeleteObject(font);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_CLOSE:
        case WM_SYSCOMMAND:
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void StartLockScreen() {
    int width = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = LockScreenWndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = L"PhantomLockScreen";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"PhantomLockScreen", nullptr,
                                WS_POPUP, 0, 0, width, height, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    ShowWindow(hwnd, SW_SHOW);
    ShowCursor(FALSE);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, width, height, SWP_SHOWWINDOW);

    MSG msg;
    while (true) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        InvalidateRect(hwnd, nullptr, FALSE);
        Sleep(33);
    }
}
