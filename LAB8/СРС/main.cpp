// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 3.
// Основная программа с меню: вызывает функции из модулей geometry,
// power, fibonacci и sorting.
//
// Сборка (из папки LAB8/СРС):
//   g++ -std=c++17 -o lab8_srs main.cpp geometry.cpp power.cpp fibonacci.cpp sorting.cpp
// Запуск:
//   ./lab8_srs

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "fibonacci.h"
#include "geometry.h"
#include "power.h"
#include "sorting.h"

#ifdef _WIN32
#include <windows.h>
#endif

void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
}

void printMenu() {
    std::cout << "\n=== Меню (СРС к л/р № 8) ===\n";
    std::cout << "1 - площадь круга (модуль geometry)\n";
    std::cout << "2 - площадь прямоугольника (модуль geometry)\n";
    std::cout << "3 - площадь треугольника (модуль geometry)\n";
    std::cout << "4 - возведение в степень: рекурсия, итерация, std::pow\n";
    std::cout << "5 - число Фибоначчи с мемоизацией\n";
    std::cout << "6 - сортировка слов по длине и алфавиту\n";
    std::cout << "0 - выход\n";
    std::cout << "Выберите пункт: ";
}

int main() {
    setupRussianConsole();

    int choice = -1;
    while (std::cin >> choice) {
        try {
            if (choice == 1) {
                double radius = 0.0;
                std::cout << "Введите радиус: ";
                std::cin >> radius;
                double area = geometry::circleArea(radius);  // может бросить исключение
                std::cout << "Площадь круга: " << area << "\n";
            } else if (choice == 2) {
                double width = 0.0, height = 0.0;
                std::cout << "Введите стороны прямоугольника: ";
                std::cin >> width >> height;
                double area = geometry::rectangleArea(width, height);
                std::cout << "Площадь прямоугольника: " << area << "\n";
            } else if (choice == 3) {
                double a = 0.0, b = 0.0, c = 0.0;
                std::cout << "Введите три стороны треугольника: ";
                std::cin >> a >> b >> c;
                double area = geometry::triangleArea(a, b, c);
                std::cout << "Площадь треугольника: " << area << "\n";
            } else if (choice == 4) {
                double base = 0.0;
                int exp = 0;
                std::cout << "Введите основание и степень: ";
                std::cin >> base >> exp;
                powers::comparePower(base, exp);
            } else if (choice == 5) {
                int n = 0;
                std::cout << "Введите n: ";
                std::cin >> n;
                std::unordered_map<int, long long> cache;
                std::cout << "F(" << n << ") с мемоизацией = "
                          << fib::fibonacci(n, cache)
                          << " (в кэше " << cache.size() << " значений)\n";
                long long calls = 0;
                std::cout << "F(" << n << ") без кэша = "
                          << fib::fibonacciSlow(n, calls)
                          << " (вызовов рекурсии: " << calls << ")\n";
            } else if (choice == 6) {
                int count = 0;
                std::cout << "Сколько слов? ";
                std::cin >> count;
                std::vector<std::string> words(count);
                std::cout << "Введите слова через пробел: ";
                for (std::string& word : words) {
                    std::cin >> word;
                }
                sorting::sortByLengthThenAlphabet(words);
                std::cout << "После сортировки: ";
                for (const std::string& word : words) {
                    std::cout << word << " ";
                }
                std::cout << "\n";
            } else if (choice == 0) {
                break;
            } else {
                std::cout << "Неизвестный пункт меню\n";
            }
        } catch (const std::exception& error) {
            // Задание 6: перехватываем исключения модуля geometry и power.
            std::cout << "Ошибка: " << error.what() << "\n";
        }
        printMenu();
    }
    std::cout << "Работа завершена.\n";
    return 0;
}
