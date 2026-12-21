// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 2.
// Реализация модуля power и сравнение производительности.

#include "power.h"

#include <chrono>     // измерение времени
#include <cmath>      // std::pow
#include <iomanip>    // std::fixed, std::setprecision
#include <iostream>
#include <stdexcept>  // std::invalid_argument

namespace powers {

namespace {

// Общая проверка: ноль нельзя возводить в отрицательную степень.
void checkInput(double base, int exp) {
    if (base == 0.0 && exp < 0) {
        throw std::invalid_argument("Ноль нельзя возводить в отрицательную степень");
    }
}

}  // namespace

double recursivePower(double base, int exp) {
    checkInput(base, exp);
    if (exp < 0) {
        // Отрицательная степень: 1 / base^|exp|.
        return 1.0 / recursivePower(base, -exp);
    }
    if (exp == 0) {
        return 1.0;  // любое число в нулевой степени равно 1
    }
    // Рекурсивный шаг: base^exp = base * base^(exp-1).
    return base * recursivePower(base, exp - 1);
}

double iterativePower(double base, int exp) {
    checkInput(base, exp);
    if (exp < 0) {
        return 1.0 / iterativePower(base, -exp);
    }
    double result = 1.0;
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}

void comparePower(double base, int exp, int repeats) {
    double recursiveValue = recursivePower(base, exp);
    double iterativeValue = iterativePower(base, exp);
    double standardValue = std::pow(base, exp);

    std::cout << "Значения для base = " << base << ", exp = " << exp << ":\n";
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "  рекурсивная:  " << recursiveValue << "\n";
    std::cout << "  итеративная:  " << iterativeValue << "\n";
    std::cout << "  std::pow:     " << standardValue << "\n";

    // Лямбда измеряет время repeats вызовов функции и возвращает сумму
    // результатов (чтобы компилятор не отбросил вызовы).
    auto measure = [&](double (*func)(double, int), const char* name) {
        auto start = std::chrono::high_resolution_clock::now();
        double sum = 0.0;
        for (int i = 0; i < repeats; ++i) {
            sum += func(base, exp);
        }
        auto finish = std::chrono::high_resolution_clock::now();
        double milliseconds =
            std::chrono::duration<double, std::milli>(finish - start).count();
        std::cout << "  " << name << ": " << std::setprecision(3)
                  << milliseconds << " мс (" << repeats << " вызовов)\n";
        return sum;
    };

    std::cout << "Время работы (" << repeats << " вызовов):\n";
    volatile double sink = 0.0;
    sink += measure(recursivePower, "рекурсивная");
    sink += measure(iterativePower, "итеративная");

    // Для std::pow отдельная лямбда: у неё другая сигнатура аргументов.
    auto start = std::chrono::high_resolution_clock::now();
    double sum = 0.0;
    for (int i = 0; i < repeats; ++i) {
        sum += std::pow(base, exp);
    }
    auto finish = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(finish - start).count();
    sink += sum;
    std::cout << "  std::pow: " << std::setprecision(3) << ms << " мс ("
              << repeats << " вызовов)\n";
    (void)sink;
}

}  // namespace powers
