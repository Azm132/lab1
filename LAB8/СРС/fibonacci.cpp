// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 4.
// Реализация чисел Фибоначчи с мемоизацией через std::unordered_map.

#include "fibonacci.h"  // подключаем заголовочный файл модуля

#include <stdexcept>  // std::invalid_argument

// Реализация функций лежит в пространстве имён fib.
namespace fib {

// Функция fibonacci — рекурсивно вычисляет F(n) с мемоизацией.
// cache хранит уже посчитанные значения, чтобы не считать их повторно.
// Возвращает F(n), при n < 0 бросает std::invalid_argument.
long long fibonacci(int n, std::unordered_map<int, long long>& cache) {
    // Числа Фибоначчи определены только для неотрицательных индексов.
    if (n < 0) {
        throw std::invalid_argument("Число Фибоначчи определено только для n >= 0");
    }
    // Базовый случай: F(0) = 0, F(1) = 1.
    if (n <= 1) {
        return n;  // F(0) = 0, F(1) = 1
    }
    // Если значение уже посчитано — берём его из кэша.
    auto it = cache.find(n);
    // Нашли в кэше — сразу возвращаем сохранённое значение.
    if (it != cache.end()) {
        return it->second;
    }
    // Иначе считаем рекурсивно и сохраняем результат в кэш.
    long long value = fibonacci(n - 1, cache) + fibonacci(n - 2, cache);
    cache[n] = value;  // запоминаем результат для следующих вызовов
    return value;      // возвращаем вычисленное число
}

// Функция fibonacciSlow — обычная рекурсия без кэша.
// calls — счётчик вызовов (растёт экспоненциально для больших n).
long long fibonacciSlow(int n, long long& calls) {
    ++calls;  // счётчик вызовов, чтобы показать разницу с кэшем
    // Проверяем, что индекс не отрицательный.
    if (n < 0) {
        throw std::invalid_argument("Число Фибоначчи определено только для n >= 0");
    }
    // Базовый случай: F(0) = 0, F(1) = 1.
    if (n <= 1) {
        return n;
    }
    // Рекурсивный шаг: сумма двух предыдущих чисел.
    return fibonacciSlow(n - 1, calls) + fibonacciSlow(n - 2, calls);
}

}  // namespace fib
