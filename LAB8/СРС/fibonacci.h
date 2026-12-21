// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 4.
// Заголовочный файл модуля fibonacci: числа Фибоначчи с мемоизацией.

#ifndef LAB8_SRS_FIBONACCI_H
#define LAB8_SRS_FIBONACCI_H

#include <unordered_map>  // кэш результатов

namespace fib {

// Рекурсивное число Фибоначчи с кэшированием (мемоизацией).
// cache хранит уже вычисленные значения: ключ — n, значение — F(n).
long long fibonacci(int n, std::unordered_map<int, long long>& cache);

// Обычная рекурсия без кэша — для сравнения скорости.
long long fibonacciSlow(int n, long long& calls);

}  // namespace fib

#endif  // LAB8_SRS_FIBONACCI_H
