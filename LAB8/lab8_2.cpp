// Лабораторная работа № 8, задание 2.
// Рекурсивное вычисление факториала.
//
// Факториал числа n (обозначается n!) — произведение всех натуральных чисел
// от 1 до n: n! = 1 * 2 * ... * n. По определению 0! = 1.
//
// Рекурсивная формула: n! = n * (n - 1)!, базовый случай: 0! = 1 и 1! = 1.

#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
}

// Вычисляет факториал числа n рекурсивно.
// Тип long long позволяет хранить значения до 20! (20! ≈ 2.43 * 10^18).
long long factorialRecursive(int n) {
    // Защита от некорректного ввода: факториал определён только для n >= 0.
    if (n < 0) {
        throw std::invalid_argument("Факториал определён только для неотрицательных чисел");
    }
    // Базовый случай — условие остановки рекурсии.
    if (n <= 1) {
        return 1;
    }
    // Рекурсивный шаг: функция вызывает саму себя с аргументом n - 1.
    return n * factorialRecursive(n - 1);
}

// Вычисляет факториал числа n с помощью обычного цикла (для сравнения).
long long factorialIterative(int n) {
    if (n < 0) {
        throw std::invalid_argument("Факториал определён только для неотрицательных чисел");
    }
    long long result = 1;
    // Умножаем result на каждое число от 1 до n.
    for (int i = 1; i <= n; ++i) {
        result *= i;
    }
    return result;
}

int main() {
    setupRussianConsole();

    std::cout << " n | n! (рекурсия) | n! (цикл)\n";
    std::cout << "---+---------------+-----------\n";
    // Для n от 0 до 20 выводим результаты обоих способов.
    for (int n = 0; n <= 20; ++n) {
        long long rec = factorialRecursive(n);
        long long itr = factorialIterative(n);
        std::cout << (n < 10 ? " " : "") << n << " | "
                  << rec << " | " << itr << "\n";
    }

    // Демонстрация обработки ошибки: факториал отрицательного числа не определён.
    try {
        factorialRecursive(-5);
    } catch (const std::invalid_argument& error) {
        std::cout << "\nОшибка (ожидаемая): " << error.what() << "\n";
    }
    return 0;
}
