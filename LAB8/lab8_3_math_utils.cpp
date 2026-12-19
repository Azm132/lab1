// Лабораторная работа № 8, задание 3.
// Реализация модуля математических функций math_utils.

#include "lab8_3_math_utils.h"  // подключаем собственный заголовочный файл

#include <cmath>      // std::pow, std::sqrt
#include <stdexcept>  // std::invalid_argument

namespace math_utils {

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    // Деление на ноль невозможно, поэтому явно сообщаем об ошибке.
    if (b == 0.0) {
        throw std::invalid_argument("Деление на ноль");
    }
    return a / b;
}

double power(double base, double exponent) {
    // std::pow — стандартная функция возведения в степень из <cmath>.
    return std::pow(base, exponent);
}

double squareRoot(double x) {
    // Корень из отрицательного числа не является вещественным числом.
    if (x < 0.0) {
        throw std::invalid_argument("Квадратный корень из отрицательного числа не определён");
    }
    return std::sqrt(x);
}

}  // namespace math_utils
