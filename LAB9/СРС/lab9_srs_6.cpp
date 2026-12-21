// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 6.
// Ленивые вычисления: первые N простых чисел (для C++ — вектор и цикл,
// без бесконечного генератора).
//
// Сборка: g++ -std=c++17 -o lab9_srs_6 lab9_srs_6.cpp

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

// Проверяет, простое ли число: делители проверяем до корня.
bool isPrime(int number) {
    if (number < 2) {
        return false;
    }
    for (int divisor = 2; 1LL * divisor * divisor <= number; ++divisor) {
        if (number % divisor == 0) {
            return false;
        }
    }
    return true;
}

// Возвращает вектор первых n простых чисел.
// Алгоритм «ленивый»: следующее число проверяется только при необходимости.
std::vector<int> firstNPrimes(int n) {
    std::vector<int> primes;
    for (int candidate = 2; static_cast<int>(primes.size()) < n; ++candidate) {
        if (isPrime(candidate)) {
            primes.push_back(candidate);
        }
    }
    return primes;
}

int main() {
    setupRussianConsole();

    const int n = 20;
    std::vector<int> primes = firstNPrimes(n);

    std::cout << "Первые " << n << " простых чисел:\n";
    for (std::size_t i = 0; i < primes.size(); ++i) {
        std::cout << primes[i];
        if (i + 1 < primes.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "\n";
    return 0;
}
