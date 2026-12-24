// Лабораторная работа № 8, задание 3.
// Реализация модуля математических функций math_utils.

#include "lab8_3_math_utils.h"  // подключаем собственный заголовочный файл

#include <cmath>      // std::pow, std::sqrt
#include <stdexcept>  // std::invalid_argument

// Объявления функций лежат в пространстве имён math_utils.
namespace math_utils {

// Функция add — возвращает сумму двух чисел a и b.
double add(double a, double b) {
    return a + b;  // складываем два аргумента
}

// Функция subtract — возвращает разность чисел a и b (a минус b).
double subtract(double a, double b) {
    return a - b;  // вычитаем b из a
}

// Функция multiply — возвращает произведение чисел a и b.
double multiply(double a, double b) {
    return a * b;  // перемножаем два аргумента
}

// Функция divide — делит a на b. При b == 0 бросает std::invalid_argument.
double divide(double a, double b) {
    // Деление на ноль невозможно, поэтому явно сообщаем об ошибке.
    if (b == 0.0) {
        throw std::invalid_argument("Деление на ноль");  // выбрасываем исключение
    }
    return a / b;  // возвращаем частное
}

// Функция power — возводит base в степень exponent.
double power(double base, double exponent) {
    // std::pow — стандартная функция возведения в степень из <cmath>.
    return std::pow(base, exponent);
}

// Функция squareRoot — возвращает квадратный корень числа x.
// При x < 0 бросает std::invalid_argument.
double squareRoot(double x) {
    // Корень из отрицательного числа не является вещественным числом.
    if (x < 0.0) {
        throw std::invalid_argument("Квадратный корень из отрицательного числа не определён");
    }
    return std::sqrt(x);  // возвращаем корень из неотрицательного числа
}

}  // namespace math_utils
