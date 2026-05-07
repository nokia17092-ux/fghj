#include "matrix_engine.h"
#include <windows.h>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <thread>

HWND hMatrixWnd = nullptr;
int screenW = 0;
int screenH = 0;

LRESULT CALLBACK MatrixWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            BitBlt(hdc, 0, 0, screenW, screenH, reinterpret_cast<HDC>(GetPropW(hwnd, L"BACKDC")), 0, 0, SRCCOPY);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_CLOSE:
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

void StartMatrixEngine() {
    screenW = GetSystemMetrics(SM_CXSCREEN);
    screenH = GetSystemMetrics(SM_CYSCREEN);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = MatrixWndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = L"MatrixLockClass";
    RegisterClassW(&wc);

    hMatrixWnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, L"MatrixLockClass", nullptr,
                                 WS_POPUP, 0, 0, screenW, screenH, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);
    ShowWindow(hMatrixWnd, SW_SHOW);

    HDC screenDC = GetDC(nullptr);
    HDC backDC = CreateCompatibleDC(screenDC);
    HBITMAP backBmp = CreateCompatibleBitmap(screenDC, screenW, screenH);
    SelectObject(backDC, backBmp);
    ReleaseDC(nullptr, screenDC);
    SetPropW(hMatrixWnd, L"BACKDC", reinterpret_cast<HANDLE>(backDC));

    std::mt19937 rng(static_cast<unsigned int>(time(nullptr)));
    std::uniform_int_distribution<int> distX(0, screenW / 16);
    const int columns = screenW / 16;
    std::vector<int> drops(columns, 0);
    for (int i = 0; i < columns; i++) drops[i] = distX(rng);

    HFONT font = CreateFontW(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");

    while (true) {
        RECT screenRect = {0, 0, screenW, screenH};
        FillRect(backDC, &screenRect, CreateSolidBrush(RGB(0, 0, 0)));
        SetTextColor(backDC, RGB(0, 255, 0));
        SetBkMode(backDC, TRANSPARENT);
        SelectObject(backDC, font);

        for (int col = 0; col < columns; col++) {
            int x = col * 16;
            int y = drops[col] * 18;
            wchar_t ch = L'0' + (rng() % 10);
            TextOutW(backDC, x, y, &ch, 1);
            if (y > screenH && (rng() % 100) > 98) drops[col] = 0;
            drops[col]++;
        }

        if (rng() % 40 == 0) {
            int rx = rng() % screenW;
            int ry = rng() % screenH;
            HBRUSH brush = CreateSolidBrush(RGB(255, 0, 0));
            Ellipse(backDC, rx, ry, rx + 80, ry + 80);
            DeleteObject(brush);
        }

        InvalidateRect(hMatrixWnd, nullptr, FALSE);
        Sleep(33);
    }

    DeleteObject(font);
    DeleteObject(backBmp);
    DeleteDC(backDC);
}
