// Лабораторная работа № 8, задание 4.
// Рекурсивные алгоритмы:
//   1) сумма цифр числа;
//   2) переворот строки;
//   3) проверка строки на палиндром;
//   4) бинарный поиск в отсортированном массиве.
//
// В каждой функции есть базовый случай (когда рекурсия останавливается)
// и рекурсивный шаг (вызов функции с меньшей задачей).

#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
}

// Возвращает сумму цифр целого числа n рекурсивно.
long long sumDigits(long long n) {
    // Работаем с модулем числа, чтобы поддержать отрицательные значения.
    if (n < 0) {
        n = -n;
    }
    // Базовый случай: одна цифра — её сумма и есть само число.
    if (n < 10) {
        return n;
    }
    // Рекурсивный шаг: последняя цифра (n % 10) + сумма цифр остатка (n / 10).
    return n % 10 + sumDigits(n / 10);
}

// Возвращает строку text, записанную в обратном порядке.
std::string reverseString(const std::string& text) {
    // Базовый случай: пустая строка или строка из одного символа
    // переворачиваются сами в себя.
    if (text.size() <= 1) {
        return text;
    }
    // Рекурсивный шаг: переворачиваем строку без первого символа
    // и дописываем первый символ в конец.
    // text.substr(1) возвращает копию строки, начиная с индекса 1.
    return reverseString(text.substr(1)) + text[0];
}

// Вспомогательная рекурсивная проверка палиндрома.
bool isPalindromeRecursive(const std::string& text) {
    // Базовый случай: строка из 0 или 1 символа — всегда палиндром.
    if (text.size() <= 1) {
        return true;
    }
    // Если крайние символы не совпадают — это не палиндром.
    if (text.front() != text.back()) {
        return false;
    }
    // Рекурсивный шаг: проверяем строку без крайних символов.
    // substr(1, size - 2) отбрасывает первый и последний символы.
    return isPalindromeRecursive(text.substr(1, text.size() - 2));
}

// Проверяет, является ли строка палиндромом (без учёта регистра и пробелов).
bool isPalindrome(const std::string& text) {
    std::string cleaned;  // строка без пробелов в нижнем регистре
    for (unsigned char c : text) {
        if (c == ' ') {
            continue;  // пропускаем пробелы
        }
        // Для латинских букв переводим в нижний регистр вручную.
        // Русские буквы в UTF-8 занимают 2 байта и остаются без изменений.
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<unsigned char>(c - 'A' + 'a');
        }
        cleaned.push_back(static_cast<char>(c));
    }
    return isPalindromeRecursive(cleaned);
}

// Рекурсивный бинарный поиск в отсортированном массиве.
// Возвращает индекс элемента target или -1, если элемента нет.
int binarySearch(const std::vector<int>& arr, int target, int low, int high) {
    // Базовый случай: границы поиска пересеклись — элемента в массиве нет.
    if (low > high) {
        return -1;
    }

    // Середина текущего отрезка.
    int mid = low + (high - low) / 2;

    if (arr[mid] == target) {
        return mid;  // нашли элемент — возвращаем его индекс
    }
    if (arr[mid] < target) {
        // Искомое число больше середины, значит оно справа от mid.
        return binarySearch(arr, target, mid + 1, high);
    }
    // Искомое число меньше середины, значит оно слева от mid.
    return binarySearch(arr, target, low, mid - 1);
}

int main() {
    setupRussianConsole();

    std::cout << "1) Сумма цифр числа:\n";
    for (long long number : {0LL, 7LL, 12345LL, 9999LL, 100500LL}) {
        std::cout << "   sumDigits(" << number << ") = " << sumDigits(number) << "\n";
    }

    std::cout << "\n2) Переворот строки:\n";
    for (const char* text : {"Python", "hello", "abcde", "abcba"}) {
        std::cout << "   reverseString(\"" << text << "\") = \""
                  << reverseString(text) << "\"\n";
    }

    std::cout << "\n3) Проверка на палиндром:\n";
    for (const char* text : {"racecar", "level", "ABBA", "Python", "step on no pets"}) {
        std::cout << "   \"" << text << "\" — палиндром? "
                  << (isPalindrome(text) ? "да" : "нет") << "\n";
    }

    std::cout << "\n4) Бинарный поиск:\n";
    std::vector<int> sortedArray = {1, 3, 5, 7, 9, 11, 13, 15};
    std::cout << "   Массив: [";
    for (size_t i = 0; i < sortedArray.size(); ++i) {
        std::cout << sortedArray[i] << (i + 1 < sortedArray.size() ? ", " : "");
    }
    std::cout << "]\n";

    for (int target : {1, 7, 15, 4, 20}) {
        int index = binarySearch(sortedArray, target, 0,
                                 static_cast<int>(sortedArray.size()) - 1);
        std::cout << "   Поиск " << target << ": ";
        if (index != -1) {
            std::cout << "индекс " << index << "\n";
        } else {
            std::cout << "не найден\n";
        }
    }
    return 0;
}
