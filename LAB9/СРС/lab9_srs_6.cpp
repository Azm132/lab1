// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 6.
// Ленивые вычисления: первые N простых чисел (для C++ — вектор и цикл,
// без бесконечного генератора).
//
// Сборка: g++ -std=c++17 -o lab9_srs_6 lab9_srs_6.cpp

#include <iostream>  // std::cout — вывод в консоль
#include <vector>    // std::vector — массив простых чисел

#ifdef _WIN32
#include <windows.h>  // для настройки кодировки консоли Windows
#endif

// Функция setupRussianConsole — включает UTF-8 в консоли Windows,
// чтобы русский текст выводился верно. Ничего не возвращает.
void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);        // кодировка ввода — UTF-8
    SetConsoleOutputCP(65001);  // кодировка вывода — UTF-8
#endif
}

// Функция isPrime — проверяет, простое ли число: делители проверяем до корня.
// Возвращает true для простого числа и false для составного.
bool isPrime(int number) {
    // Числа меньше 2 простыми не являются.
    if (number < 2) {
        return false;
    }
    // Перебираем делители от 2 до sqrt(number).
    // 1LL * divisor * divisor защищает от переполнения int.
    for (int divisor = 2; 1LL * divisor * divisor <= number; ++divisor) {
        // Если делитель найден — число составное.
        if (number % divisor == 0) {
            return false;
        }
    }
    return true;  // делителей нет — число простое
}

// Функция firstNPrimes — возвращает вектор первых n простых чисел.
// Алгоритм «ленивый»: следующее число проверяется только при необходимости.
std::vector<int> firstNPrimes(int n) {
    std::vector<int> primes;  // накопленный список простых чисел
    // Проверяем кандидатов по возрастанию, пока не наберём n простых.
    for (int candidate = 2; static_cast<int>(primes.size()) < n; ++candidate) {
        // Если кандидат простой — добавляем его в список.
        if (isPrime(candidate)) {
            primes.push_back(candidate);
        }
    }
    return primes;  // возвращаем первые n простых чисел
}

// Функция main — точка входа: печатает первые 20 простых чисел.
// Возвращает 0.
int main() {
    setupRussianConsole();  // включаем русский вывод

    const int n = 20;  // сколько простых чисел нужно
    // Получаем первые n простых чисел.
    std::vector<int> primes = firstNPrimes(n);

    // Печатаем заголовок.
    std::cout << "Первые " << n << " простых чисел:\n";
    // Выводим числа через запятую.
    for (std::size_t i = 0; i < primes.size(); ++i) {
        std::cout << primes[i];  // печатаем число
        // Запятую ставим между числами, после последнего — нет.
        if (i + 1 < primes.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "\n";
    return 0;  // успешное завершение программы
}
