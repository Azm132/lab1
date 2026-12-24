// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 4.
// Заголовочный файл модуля fibonacci: числа Фибоначчи с мемоизацией.

#ifndef LAB8_SRS_FIBONACCI_H
#define LAB8_SRS_FIBONACCI_H

#include <unordered_map>  // кэш результатов (хэш-таблица)

// Пространство имён модуля, чтобы имена не конфликтовали с другими файлами.
namespace fib {

// Функция fibonacci — рекурсивное число Фибоначчи с кэшированием (мемоизацией).
// cache хранит уже вычисленные значения: ключ — n, значение — F(n).
// Возвращает F(n), при n < 0 бросает std::invalid_argument.
long long fibonacci(int n, std::unordered_map<int, long long>& cache);

// Функция fibonacciSlow — обычная рекурсия без кэша (для сравнения скорости).
// calls — счётчик вызовов, увеличивается на каждом входе в функцию.
long long fibonacciSlow(int n, long long& calls);

}  // namespace fib

#endif  // LAB8_SRS_FIBONACCI_H
