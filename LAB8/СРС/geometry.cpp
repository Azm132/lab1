// Лабораторная работа № 8. Самостоятельная работа (СРС), задания 1 и 6.
// Реализация модуля geometry.

#include "geometry.h"

#include <cmath>      // std::sqrt
#include <stdexcept>  // std::invalid_argument

namespace geometry {

double circleArea(double radius, double pi) {
    // Задание 6: проверяем корректность входных данных.
    if (radius < 0.0) {
        throw std::invalid_argument("Радиус не может быть отрицательным");
    }
    if (pi <= 0.0) {
        throw std::invalid_argument("Точность pi должна быть положительной");
    }
    return pi * radius * radius;
}

double rectangleArea(double width, double height) {
    if (width <= 0.0 || height <= 0.0) {
        throw std::invalid_argument("Стороны прямоугольника должны быть положительными");
    }
    return width * height;
}

double triangleArea(double a, double b, double c) {
    if (a <= 0.0 || b <= 0.0 || c <= 0.0) {
        throw std::invalid_argument("Стороны треугольника должны быть положительными");
    }
    // Неравенство треугольника: сумма любых двух сторон больше третьей.
    if (a + b <= c || a + c <= b || b + c <= a) {
        throw std::invalid_argument("Треугольник с такими сторонами не существует");
    }
    double semiPerimeter = (a + b + c) / 2.0;  // полупериметр
    return std::sqrt(semiPerimeter * (semiPerimeter - a) *
                     (semiPerimeter - b) * (semiPerimeter - c));
}

}  // namespace geometry
