// Лабораторная работа № 8, задание 3.
// Основная программа, демонстрирующая работу модуля math_utils.
//
// Сборка (из папки LAB8):
//   g++ -std=c++17 -o lab8_3 lab8_3.cpp lab8_3_math_utils.cpp
// Запуск:
//   ./lab8_3

#include <iostream>   // std::cout — вывод в консоль
#include <stdexcept>  // std::invalid_argument — обработка ошибок

#include "lab8_3_math_utils.h"  // подключаем собственный модуль

#ifdef _WIN32
#include <windows.h>  // для настройки кодировки консоли Windows
#endif

// Функция setupRussianConsole — включает UTF-8 в консоли Windows,
// чтобы русский текст выводился верно. Ничего не возвращает.
void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);        // кодировка ввода — UTF-8
    SetConsoleOutputCP(65001);  // кодировка вывода — UTF-8
#endif
}

// Функция main — точка входа: вызывает функции из модуля math_utils
// разными способами и показывает обработку исключений. Возвращает 0.
int main() {
    setupRussianConsole();  // включаем русский вывод

    // Печатаем заголовок первого способа — через имя пространства имён.
    std::cout << "Через имя пространства имён math_utils:\n";
    // Вызываем multiply через полное имя и печатаем результат.
    std::cout << "  multiply(3, 4) = " << math_utils::multiply(3, 4) << "\n";
    // Вызываем subtract через полное имя и печатаем результат.
    std::cout << "  subtract(10, 3) = " << math_utils::subtract(10, 3) << "\n";
    // Вызываем power через полное имя и печатаем результат.
    std::cout << "  power(2, 10) = " << math_utils::power(2, 10) << "\n";
    // Вызываем squareRoot через полное имя и печатаем результат.
    std::cout << "  squareRoot(49) = " << math_utils::squareRoot(49) << "\n";
    // Печатаем константу PI из модуля.
    std::cout << "  PI = " << math_utils::PI << "\n";
    // Печатаем константу E из модуля.
    std::cout << "  E = " << math_utils::E << "\n";

    // Способ 2: подключить имена из пространства имён в текущую область.
    using math_utils::add;     // делаем add видимой без префикса math_utils::
    using math_utils::divide;  // делаем divide видимой без префикса math_utils::

    // Печатаем заголовок второго способа вызова.
    std::cout << "\nЧерез подключённые имена:\n";
    // Вызываем add напрямую и печатаем результат.
    std::cout << "  add(3, 5) = " << add(3, 5) << "\n";
    // Вызываем divide напрямую и печатаем результат.
    std::cout << "  divide(10, 2) = " << divide(10, 2) << "\n";

    // Обработка исключений: деление на ноль и корень из отрицательного числа.
    std::cout << "\nОбработка исключений:\n";
    try {
        // Пробуем поделить на ноль — функция должна бросить исключение.
        divide(10, 0);
    } catch (const std::invalid_argument& error) {
        // Ловим исключение и печатаем его текст.
        std::cout << "  Ошибка (ожидаемая): " << error.what() << "\n";
    }

    try {
        // Пробуем извлечь корень из отрицательного числа.
        math_utils::squareRoot(-4);
    } catch (const std::invalid_argument& error) {
        // Ловим исключение и печатаем его текст.
        std::cout << "  Ошибка (ожидаемая): " << error.what() << "\n";
    }
    return 0;  // успешное завершение программы
}
