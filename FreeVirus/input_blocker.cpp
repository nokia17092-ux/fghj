#include "input_blocker.h"
#include <chrono>
#include <thread>

HHOOK keyboardHook = nullptr;
HHOOK mouseHook = nullptr;
bool invertMouse = false;

void StartInputBlocker() {
    keyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardHookProc, nullptr, 0);
    mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseHookProc, nullptr, 0);

    while (true) {
        if ((GetAsyncKeyState(VK_LMENU) & 0x8000) && (GetAsyncKeyState(VK_TAB) & 0x8000)) {
            Sleep(100);
        }
        if (GetAsyncKeyState(VK_LWIN) & 0x8000) {
            Sleep(100);
        }
        if (rand() % 300 == 0) {
            invertMouse = !invertMouse;
            std::thread([]() { Sleep(10000); }).detach();
        }
        Sleep(200);
    }
}

LRESULT CALLBACK KeyboardHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        KBDLLHOOKSTRUCT* data = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            if (data->vkCode == VK_ESCAPE || data->vkCode == VK_F4 || data->vkCode == VK_LWIN || data->vkCode == VK_RWIN) {
                return 1;
            }
            if ((GetAsyncKeyState(VK_MENU) & 0x8000) && data->vkCode == VK_TAB) return 1;
            if ((GetAsyncKeyState(VK_LCONTROL) & 0x8000) && data->vkCode == VK_ESCAPE) return 1;
        }
    }
    return CallNextHookEx(keyboardHook, nCode, wParam, lParam);
}

LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        MSLLHOOKSTRUCT* info = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
        if (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN) {
            Sleep(rand() % 200 + 150);
        }
        if (invertMouse && wParam == WM_MOUSEMOVE) {
            POINT pt = info->pt;
            SetCursorPos(GetSystemMetrics(SM_CXSCREEN) - pt.x, GetSystemMetrics(SM_CYSCREEN) - pt.y);
        }
    }
    return CallNextHookEx(mouseHook, nCode, wParam, lParam);
}
