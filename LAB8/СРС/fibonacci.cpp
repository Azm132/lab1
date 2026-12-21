// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 4.
// Реализация чисел Фибоначчи с мемоизацией через std::unordered_map.

#include "fibonacci.h"

#include <stdexcept>  // std::invalid_argument

namespace fib {

long long fibonacci(int n, std::unordered_map<int, long long>& cache) {
    if (n < 0) {
        throw std::invalid_argument("Число Фибоначчи определено только для n >= 0");
    }
    if (n <= 1) {
        return n;  // F(0) = 0, F(1) = 1
    }
    // Если значение уже посчитано — берём его из кэша.
    auto it = cache.find(n);
    if (it != cache.end()) {
        return it->second;
    }
    // Иначе считаем рекурсивно и сохраняем результат в кэш.
    long long value = fibonacci(n - 1, cache) + fibonacci(n - 2, cache);
    cache[n] = value;
    return value;
}

long long fibonacciSlow(int n, long long& calls) {
    ++calls;  // счётчик вызовов, чтобы показать разницу с кэшем
    if (n < 0) {
        throw std::invalid_argument("Число Фибоначчи определено только для n >= 0");
    }
    if (n <= 1) {
        return n;
    }
    return fibonacciSlow(n - 1, calls) + fibonacciSlow(n - 2, calls);
}

}  // namespace fib
