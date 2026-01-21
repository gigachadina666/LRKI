#include <windows.h>
#include <iostream>
#include <cctype>
#include <cwctype>
#include <string>

// =================== ANSI функции ===================

// Функция countwords_a: подсчитывает количество слов в ANSI-строке
int countwords_a(const char* str) {
    int count = 0;
    bool inWord = false;

    while (*str) {
        // Проверяем, является ли символ разделителем
        if (*str == ' ' || *str == '\t' || *str == ',' || *str == '.' ||
            *str == '!' || *str == '?' || *str == ';' || *str == ':') {
            if (inWord) {
                count++;
                inWord = false;
            }
        }
        else {
            if (!inWord) inWord = true;
        }
        str++;
    }

    // Если строка заканчивалась словом
    if (inWord) count++;
    return count;
}

// Функция reversestring_a: переворачивает ANSI-строку
void reversestring_a(char* str) {
    int len = 0;
    // Находим длину строки
    while (str[len] != '\0') len++;

    // Меняем симметричные символы местами
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

// Функция isstringpalindrome_a: проверяет, является ли ANSI-строка палиндромом
BOOL isstringpalindrome_a(const char* str) {
    int len = 0;
    while (str[len] != '\0') len++;

    // Создаем временную строку без пробелов и в нижнем регистре
    char* temp = new char[len + 1];
    int tempLen = 0;

    for (int i = 0; i < len; i++) {
        if (str[i] != ' ') {
            temp[tempLen] = tolower(str[i]);
            tempLen++;
        }
    }
    temp[tempLen] = '\0';

    // Проверяем, является ли строка палиндромом
    BOOL result = TRUE;
    for (int i = 0; i < tempLen / 2; i++) {
        if (temp[i] != temp[tempLen - 1 - i]) {
            result = FALSE;
            break;
        }
    }

    delete[] temp;
    return result;
}

// =================== UNICODE функции ===================

// Функция countwords_w: подсчитывает количество слов в Unicode-строке
int countwords_w(const wchar_t* str) {
    int count = 0;
    bool inWord = false;

    while (*str) {
        // Проверяем, является ли символ разделителем
        if (*str == L' ' || *str == L'\t' || *str == L',' || *str == L'.' ||
            *str == L'!' || *str == L'?' || *str == L';' || *str == L':') {
            if (inWord) {
                count++;
                inWord = false;
            }
        }
        else {
            if (!inWord) inWord = true;
        }
        str++;
    }

    if (inWord) count++;
    return count;
}

// Функция reversestring_w: переворачивает Unicode-строку
void reversestring_w(wchar_t* str) {
    int len = 0;
    while (str[len] != L'\0') len++;

    for (int i = 0; i < len / 2; i++) {
        wchar_t temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

// Функция isstringpalindrome_w: проверяет, является ли Unicode-строка палиндромом
BOOL isstringpalindrome_w(const wchar_t* str) {
    int len = 0;
    while (str[len] != L'\0') len++;

    // Создаем временную строку без пробелов и в нижнем регистре
    wchar_t* temp = new wchar_t[len + 1];
    int tempLen = 0;

    for (int i = 0; i < len; i++) {
        if (str[i] != L' ') {
            temp[tempLen] = towlower(str[i]);
            tempLen++;
        }
    }
    temp[tempLen] = L'\0';

    // Проверяем, является ли строка палиндромом
    BOOL result = TRUE;
    for (int i = 0; i < tempLen / 2; i++) {
        if (temp[i] != temp[tempLen - 1 - i]) {
            result = FALSE;
            break;
        }
    }

    delete[] temp;
    return result;
}

// Функция для вывода ошибок с помощью FormatMessage
void PrintError(const char* context) {
    DWORD errorCode = GetLastError();
    if (errorCode == 0) {
        return;
    }

    LPSTR errorMessage = nullptr;
    DWORD size = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        errorCode,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&errorMessage,
        0,
        NULL
    );

    if (size > 0) {
        std::cerr << context << " Ошибка (код " << errorCode << "): " << errorMessage;
    }
    else {
        std::cerr << context << " Не удалось получить сообщение об ошибке для кода: " << errorCode << std::endl;
    }

    if (errorMessage != nullptr) {
        LocalFree(errorMessage);
    }
}

// =================== Основная программа ===================
int main() {
    // Устанавливаем кодировку для консоли
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "=== Лабораторная работа 2. Вариант 3: Обработка и анализ строк ===\n" << std::endl;

    // ===== ДЕМОНСТРАЦИЯ ANSI-ФУНКЦИЙ =====
    std::cout << "=== ДЕМОНСТРАЦИЯ ANSI-ФУНКЦИЙ ===" << std::endl;

    // Тест 1: Простая строка
    char ansiStr1[256] = "Hello, World! This is a test.";
    std::cout << "\nТест 1: \"" << ansiStr1 << "\"" << std::endl;
    std::cout << "Количество слов: " << countwords_a(ansiStr1) << std::endl;

    char ansiCopy1[256];
    strcpy_s(ansiCopy1, ansiStr1);
    reversestring_a(ansiCopy1);
    std::cout << "Перевернутая строка: \"" << ansiCopy1 << "\"" << std::endl;

    // Тест 2: Палиндром
    char ansiStr2[256] = "А роза упала на лапу Азора";
    std::cout << "\nТест 2: \"" << ansiStr2 << "\"" << std::endl;
    std::cout << "Палиндром? " << (isstringpalindrome_a(ansiStr2) ? "ДА" : "НЕТ") << std::endl;
    std::cout << "Количество слов: " << countwords_a(ansiStr2) << std::endl;

    // Тест 3: Еще один палиндром
    char ansiStr3[256] = "racecar";
    std::cout << "\nТест 3: \"" << ansiStr3 << "\"" << std::endl;
    std::cout << "Палиндром? " << (isstringpalindrome_a(ansiStr3) ? "ДА" : "НЕТ") << std::endl;

    // Тест 4: Пустая строка
    char ansiStr4[256] = "";
    std::cout << "\nТест 4: Пустая строка" << std::endl;
    std::cout << "Количество слов: " << countwords_a(ansiStr4) << std::endl;
    std::cout << "Палиндром? " << (isstringpalindrome_a(ansiStr4) ? "ДА" : "НЕТ") << std::endl;

    // ===== ДЕМОНСТРАЦИЯ UNICODE-ФУНКЦИЙ =====
    std::wcout << L"\n\n=== ДЕМОНСТРАЦИЯ UNICODE-ФУНКЦИЙ ===" << std::endl;

    // Тест 1: Простая строка на английском
    wchar_t unicodeStr1[256] = L"Hello, World! This is a test.";
    std::wcout << L"\nТест 1: \"" << unicodeStr1 << L"\"" << std::endl;
    std::wcout << L"Количество слов: " << countwords_w(unicodeStr1) << std::endl;

    wchar_t unicodeCopy1[256];
    wcscpy_s(unicodeCopy1, unicodeStr1);
    reversestring_w(unicodeCopy1);
    std::wcout << L"Перевернутая строка: \"" << unicodeCopy1 << L"\"" << std::endl;

    // Тест 2: Палиндром на русском
    wchar_t unicodeStr2[256] = L"А роза упала на лапу Азора";
    std::wcout << L"\nТест 2: \"" << unicodeStr2 << L"\"" << std::endl;
    std::wcout << L"Палиндром? " << (isstringpalindrome_w(unicodeStr2) ? L"ДА" : L"НЕТ") << std::endl;
    std::wcout << L"Количество слов: " << countwords_w(unicodeStr2) << std::endl;

    // Тест 3: Строка с разными символами
    wchar_t unicodeStr3[256] = L"Привет, мир! Как дела?";
    std::wcout << L"\nТест 3: \"" << unicodeStr3 << L"\"" << std::endl;
    std::wcout << L"Количество слов: " << countwords_w(unicodeStr3) << std::endl;

    wchar_t unicodeCopy3[256];
    wcscpy_s(unicodeCopy3, unicodeStr3);
    reversestring_w(unicodeCopy3);
    std::wcout << L"Перевернутая строка: \"" << unicodeCopy3 << L"\"" << std::endl;

    // ===== ПРЕОБРАЗОВАНИЕ UNICODE В UTF-8 =====
    std::cout << "\n\n=== ПРЕОБРАЗОВАНИЕ UNICODE В UTF-8 ===" << std::endl;

    wchar_t unicodeText[] = L"Пример Unicode строки для преобразования в UTF-8";
    int utf8Size = WideCharToMultiByte(CP_UTF8, 0, unicodeText, -1, NULL, 0, NULL, NULL);

    if (utf8Size == 0) {
        PrintError("WideCharToMultiByte (размер буфера)");
    }
    else {
        char* utf8Buffer = new char[utf8Size];
        if (WideCharToMultiByte(CP_UTF8, 0, unicodeText, -1, utf8Buffer, utf8Size, NULL, NULL) == 0) {
            PrintError("WideCharToMultiByte (преобразование)");
        }
        else {
            std::cout << "Успешное преобразование Unicode в UTF-8!" << std::endl;
            std::cout << "Длина UTF-8 строки: " << utf8Size - 1 << " байт" << std::endl;
            std::cout << "Первые 60 байт в HEX: ";
            for (int i = 0; i < 60 && i < utf8Size; i++) {
                printf("%02X ", (unsigned char)utf8Buffer[i]);
            }
            std::cout << std::endl;
        }
        delete[] utf8Buffer;
    }

    // ===== ПРЕОБРАЗОВАНИЕ UTF-8 В UNICODE =====
    std::cout << "\n=== ПРЕОБРАЗОВАНИЕ UTF-8 В UNICODE ===" << std::endl;

    // Создаем UTF-8 строку (русский текст в UTF-8)
    char utf8Text[] = {
        '\xD0', '\x9F', '\xD1', '\x80', '\xD0', '\xB8', '\xD0', '\xBC', '\xD0', '\xB5',
        '\xD1', '\x80', ' ', '\xD1', '\x81', '\xD1', '\x82', '\xD1', '\x80', '\xD0',
        '\xBE', '\xD0', '\xBA', '\xD0', '\xB8', ' ', '\xD0', '\xB2', ' ', 'U', 'T',
        'F', '-', '8', '\0'
    };

    int unicodeSize = MultiByteToWideChar(CP_UTF8, 0, utf8Text, -1, NULL, 0);

    if (unicodeSize == 0) {
        PrintError("MultiByteToWideChar (размер буфера)");
    }
    else {
        wchar_t* unicodeBuffer = new wchar_t[unicodeSize];
        if (MultiByteToWideChar(CP_UTF8, 0, utf8Text, -1, unicodeBuffer, unicodeSize) == 0) {
            PrintError("MultiByteToWideChar (преобразование)");
        }
        else {
            std::wcout << L"Успешное преобразование UTF-8 в Unicode!" << std::endl;
            std::wcout << L"Результат: \"" << unicodeBuffer << L"\"" << std::endl;
            std::cout << "Длина Unicode строки: " << unicodeSize - 1 << " символов" << std::endl;
        }
        delete[] unicodeBuffer;
    }

    // ===== ТЕСТИРОВАНИЕ ОШИБОК =====
    std::cout << "\n=== ТЕСТИРОВАНИЕ ОШИБОК ===" << std::endl;

    // Тест с неверной кодовой страницей
    wchar_t testText[] = L"Test string";
    int wrongSize = WideCharToMultiByte(9999, 0, testText, -1, NULL, 0, NULL, NULL);
    if (wrongSize == 0) {
        PrintError("Тест ошибки: WideCharToMultiByte с неверной кодовой страницей");
    }

    std::cout << "\n\n=== ЗАВЕРШЕНИЕ РАБОТЫ ===" << std::endl;
    system("pause");
    return 0;
}
