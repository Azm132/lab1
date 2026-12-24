// Лабораторная работа № 8. Самостоятельная работа (СРС), задания 1 и 6.
// Реализация модуля geometry.

#include "geometry.h"  // подключаем объявления модуля

#include <cmath>      // std::sqrt
#include <stdexcept>  // std::invalid_argument

// Реализация функций находится в пространстве имён geometry.
namespace geometry {

// Функция circleArea — вычисляет площадь круга по радиусу radius
// и числу pi (по умолчанию PI). При некорректных данных бросает исключение.
double circleArea(double radius, double pi) {
    // Задание 6: проверяем корректность входных данных.
    // Радиус не может быть отрицательным.
    if (radius < 0.0) {
        throw std::invalid_argument("Радиус не может быть отрицательным");
    }
    // Число pi должно быть положительным.
    if (pi <= 0.0) {
        throw std::invalid_argument("Точность pi должна быть положительной");
    }
    // Площадь круга: S = pi * r^2.
    return pi * radius * radius;
}

// Функция rectangleArea — вычисляет площадь прямоугольника
// со сторонами width и height. Проверяет положительность сторон.
double rectangleArea(double width, double height) {
    // Любая сторона должна быть строго положительной.
    if (width <= 0.0 || height <= 0.0) {
        throw std::invalid_argument("Стороны прямоугольника должны быть положительными");
    }
    // Площадь прямоугольника: S = width * height.
    return width * height;
}

// Функция triangleArea — вычисляет площадь треугольника по трём сторонам
// по формуле Герона. Проверяет существование треугольника.
double triangleArea(double a, double b, double c) {
    // Все стороны должны быть строго положительными.
    if (a <= 0.0 || b <= 0.0 || c <= 0.0) {
        throw std::invalid_argument("Стороны треугольника должны быть положительными");
    }
    // Неравенство треугольника: сумма любых двух сторон больше третьей.
    if (a + b <= c || a + c <= b || b + c <= a) {
        throw std::invalid_argument("Треугольник с такими сторонами не существует");
    }
    double semiPerimeter = (a + b + c) / 2.0;  // полупериметр
    // Формула Герона: S = sqrt(p * (p - a) * (p - b) * (p - c)).
    return std::sqrt(semiPerimeter * (semiPerimeter - a) *
                     (semiPerimeter - b) * (semiPerimeter - c));
}

}  // namespace geometry
