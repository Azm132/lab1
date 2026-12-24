// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 2.
// Реализация модуля power и сравнение производительности.

#include "power.h"  // подключаем объявления модуля

#include <chrono>     // измерение времени (std::chrono)
#include <cmath>      // std::pow
#include <iomanip>    // std::fixed, std::setprecision
#include <iostream>   // std::cout — вывод в консоль
#include <stdexcept>  // std::invalid_argument

// Реализация функций находится в пространстве имён powers.
namespace powers {

// Анонимное пространство имён: вспомогательные функции видны только в этом файле.
namespace {

// Функция checkInput — общая проверка аргументов: ноль нельзя возводить
// в отрицательную степень. Бросает std::invalid_argument при ошибке.
void checkInput(double base, int exp) {
    // Если основание 0, а степень отрицательная — это деление на ноль.
    if (base == 0.0 && exp < 0) {
        throw std::invalid_argument("Ноль нельзя возводить в отрицательную степень");
    }
}

}  // namespace

// Функция recursivePower — рекурсивно вычисляет base в степени exp.
// При некорректных аргументах бросает исключение.
double recursivePower(double base, int exp) {
    checkInput(base, exp);  // проверяем корректность аргументов
    // Отрицательная степень обрабатывается через обратную величину.
    if (exp < 0) {
        // Отрицательная степень: 1 / base^|exp|.
        return 1.0 / recursivePower(base, -exp);
    }
    // Базовый случай рекурсии: любое число в степени 0 равно 1.
    if (exp == 0) {
        return 1.0;  // любое число в нулевой степени равно 1
    }
    // Рекурсивный шаг: base^exp = base * base^(exp-1).
    return base * recursivePower(base, exp - 1);
}

// Функция iterativePower — вычисляет base в степени exp обычным циклом.
// При некорректных аргументах бросает исключение.
double iterativePower(double base, int exp) {
    checkInput(base, exp);  // проверяем корректность аргументов
    // Для отрицательной степени считаем обратную величину.
    if (exp < 0) {
        return 1.0 / iterativePower(base, -exp);
    }
    double result = 1.0;  // начальное произведение
    // Умножаем результат на base ровно exp раз.
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;  // возвращаем base^exp
}

// Функция comparePower — печатает результаты трёх способов возведения
// в степень и измеряет время работы каждого (repeats вызовов).
void comparePower(double base, int exp, int repeats) {
    double recursiveValue = recursivePower(base, exp);   // рекурсивный результат
    double iterativeValue = iterativePower(base, exp);   // итеративный результат
    double standardValue = std::pow(base, exp);          // результат std::pow

    // Печатаем заголовок с исходными аргументами.
    std::cout << "Значения для base = " << base << ", exp = " << exp << ":\n";
    // Настраиваем вывод: фиксированная точка и 6 знаков после запятой.
    std::cout << std::fixed << std::setprecision(6);
    // Печатаем результат рекурсивной функции.
    std::cout << "  рекурсивная:  " << recursiveValue << "\n";
    // Печатаем результат итеративной функции.
    std::cout << "  итеративная:  " << iterativeValue << "\n";
    // Печатаем результат стандартной функции.
    std::cout << "  std::pow:     " << standardValue << "\n";

    // Лямбда измеряет время repeats вызовов функции и возвращает сумму
    // результатов (чтобы компилятор не отбросил вызовы).
    auto measure = [&](double (*func)(double, int), const char* name) {
        // Запоминаем время старта.
        auto start = std::chrono::high_resolution_clock::now();
        double sum = 0.0;  // сумма результатов вызовов
        // Вызываем функцию repeats раз.
        for (int i = 0; i < repeats; ++i) {
            sum += func(base, exp);
        }
        // Запоминаем время окончания.
        auto finish = std::chrono::high_resolution_clock::now();
        // Переводим разницу времени в миллисекунды.
        double milliseconds =
            std::chrono::duration<double, std::milli>(finish - start).count();
        // Печатаем название способа и время работы.
        std::cout << "  " << name << ": " << std::setprecision(3)
                  << milliseconds << " мс (" << repeats << " вызовов)\n";
        return sum;  // возвращаем сумму, чтобы результат не был отброшен
    };

    // Сообщаем, сколько вызовов будет сделано для замера.
    std::cout << "Время работы (" << repeats << " вызовов):\n";
    volatile double sink = 0.0;  // приёмник результатов, чтобы вызовы не удалили
    // Измеряем рекурсивную версию.
    sink += measure(recursivePower, "рекурсивная");
    // Измеряем итеративную версию.
    sink += measure(iterativePower, "итеративная");

    // Для std::pow отдельная лямбда: у неё другая сигнатура аргументов.
    // Запоминаем время старта замера.
    auto start = std::chrono::high_resolution_clock::now();
    double sum = 0.0;  // сумма результатов std::pow
    // Вызываем std::pow repeats раз.
    for (int i = 0; i < repeats; ++i) {
        sum += std::pow(base, exp);
    }
    // Запоминаем время окончания замера.
    auto finish = std::chrono::high_resolution_clock::now();
    // Переводим время работы в миллисекунды.
    double ms = std::chrono::duration<double, std::milli>(finish - start).count();
    sink += sum;  // сохраняем сумму, чтобы вызовы не были удалены
    // Печатаем время работы std::pow.
    std::cout << "  std::pow: " << std::setprecision(3) << ms << " мс ("
              << repeats << " вызовов)\n";
    (void)sink;  // явно говорим, что переменная используется только для «якоря»
}

}  // namespace powers
