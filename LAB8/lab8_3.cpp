// Лабораторная работа № 8, задание 3.
// Основная программа, демонстрирующая работу модуля math_utils.
//
// Сборка (из папки LAB8):
//   g++ -std=c++17 -o lab8_3 lab8_3.cpp lab8_3_math_utils.cpp
// Запуск:
//   ./lab8_3

#include <iostream>
#include <stdexcept>  // std::invalid_argument

#include "lab8_3_math_utils.h"  // подключаем собственный модуль

#ifdef _WIN32
#include <windows.h>
#endif

void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
}

int main() {
    setupRussianConsole();

    std::cout << "Через имя пространства имён math_utils:\n";
    std::cout << "  multiply(3, 4) = " << math_utils::multiply(3, 4) << "\n";
    std::cout << "  subtract(10, 3) = " << math_utils::subtract(10, 3) << "\n";
    std::cout << "  power(2, 10) = " << math_utils::power(2, 10) << "\n";
    std::cout << "  squareRoot(49) = " << math_utils::squareRoot(49) << "\n";
    std::cout << "  PI = " << math_utils::PI << "\n";
    std::cout << "  E = " << math_utils::E << "\n";

    // Способ 2: подключить имена из пространства имён в текущую область.
    using math_utils::add;
    using math_utils::divide;

    std::cout << "\nЧерез подключённые имена:\n";
    std::cout << "  add(3, 5) = " << add(3, 5) << "\n";
    std::cout << "  divide(10, 2) = " << divide(10, 2) << "\n";

    // Обработка исключений: деление на ноль и корень из отрицательного числа.
    std::cout << "\nОбработка исключений:\n";
    try {
        divide(10, 0);
    } catch (const std::invalid_argument& error) {
        std::cout << "  Ошибка (ожидаемая): " << error.what() << "\n";
    }

    try {
        math_utils::squareRoot(-4);
    } catch (const std::invalid_argument& error) {
        std::cout << "  Ошибка (ожидаемая): " << error.what() << "\n";
    }
    return 0;
}
