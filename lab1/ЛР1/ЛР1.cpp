#include <windows.h>
#include <iostream>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    DWORD start = GetTickCount();
    std::cout << "Программа запущена\n";

    bool running = true;
    while (running) {
        int first = MessageBox(NULL, L"Программа запущена. Остановить?", L"Таймер", MB_OKCANCEL | MB_ICONQUESTION);

        if (first == IDOK) {
            running = false;
        }
        else if (first == IDCANCEL) {
            int second = MessageBox(NULL, L"Вы уверены?", L"Подтверждение", MB_YESNO | MB_ICONQUESTION);

            if (second == IDYES) {
                running = false;
            }
        }
    }

    DWORD end = GetTickCount();
    DWORD time = end - start;

    int sec = time / 1000;
    int min = sec / 60;
    int hour = min / 60;
    int day = hour / 24;

    sec %= 60;
    min %= 60;
    hour %= 24;

    std::cout << "\nПрограмма работала: ";
    if (day > 0) std::cout << day << " дней ";
    if (hour > 0) std::cout << hour << " часов ";
    if (min > 0) std::cout << min << " минут ";
    std::cout << sec << " секунд\n";

    system("pause");
    return 0;
}
