// Лабораторная работа № 8, задание 3.
// Заголовочный файл модуля математических функций math_utils.
//
// В заголовочном файле хранятся только ОБЪЯВЛЕНИЯ функций и константы,
// а их реализации находятся в файле lab8_3_math_utils.cpp.

#ifndef LAB8_3_MATH_UTILS_H  // защита от повторного включения (include guard)
#define LAB8_3_MATH_UTILS_H

// Собственное пространство имён, чтобы имена функций не конфликтовали
// с функциями из других файлов и стандартной библиотеки.
namespace math_utils {

// Константы модуля. constexpr вычисляется на этапе компиляции.
constexpr double PI = 3.141592653589793;
constexpr double E = 2.718281828459045;

// Возвращает сумму чисел a и b.
double add(double a, double b);

// Возвращает разность чисел a и b (a минус b).
double subtract(double a, double b);

// Возвращает произведение чисел a и b.
double multiply(double a, double b);

// Делит a на b. Бросает std::invalid_argument при делении на ноль.
double divide(double a, double b);

// Возводит base в степень exponent.
double power(double base, double exponent);

// Возвращает квадратный корень числа x.
// Бросает std::invalid_argument, если x < 0.
double squareRoot(double x);

}  // namespace math_utils

#endif  // LAB8_3_MATH_UTILS_H
