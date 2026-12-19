// Лабораторная работа № 9, задание 3.
// Числа Фибоначчи: 0, 1, 1, 2, 3, 5, 8, 13, ...
//
// В C++ нет прямого аналога Python-генераторам с yield (до C++20/23).
// Поэтому здесь функция возвращает вектор первых count чисел.
// Бесконечный генератор в C++ потребовал бы класса-итератора или корутины —
// это заметно сложнее, что и обсуждается в лабораторной.

#include <iostream>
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

// Возвращает вектор первых count чисел Фибоначчи.
// Тип long long позволяет хранить числа до F(92).
std::vector<long long> fibonacciFirst(int count) {
    std::vector<long long> numbers;
    if (count <= 0) {
        return numbers;  // пустой вектор, если запрошено 0 или меньше
    }

    long long a = 0;  // F(1) = 0
    long long b = 1;  // F(2) = 1
    for (int i = 0; i < count; ++i) {
        numbers.push_back(a);  // добавляем текущее число в конец вектора
        long long next = a + b;  // следующее число равно сумме двух предыдущих
        a = b;                   // сдвигаем пару
        b = next;
    }
    return numbers;
}

int main() {
    setupRussianConsole();

    const int N = 10;
    std::vector<long long> fib = fibonacciFirst(N);

    std::cout << "Первые " << N << " чисел Фибоначчи:\n";
    for (int i = 0; i < N; ++i) {
        // i + 1 — человеческий номер числа (с единицы).
        std::cout << "  F(" << (i + 1) << ") = " << fib[i] << "\n";
    }
    return 0;
}
