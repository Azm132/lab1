// Лабораторная работа № 8. Самостоятельная работа (СРС), задания 1 и 6.
// Заголовочный файл модуля geometry: вычисление площадей фигур.
//
// В заголовке хранятся только объявления функций, реализация — в geometry.cpp.

#ifndef LAB8_SRS_GEOMETRY_H
#define LAB8_SRS_GEOMETRY_H

// Пространство имён модуля geometry.
namespace geometry {

// Число пи. Используется как значение параметра по умолчанию.
constexpr double PI = 3.14159265358979323846;

// Функция circleArea — площадь круга радиуса radius.
// pi — параметр по умолчанию: его можно не передавать, тогда берётся PI.
// Бросает std::invalid_argument, если radius < 0 или pi <= 0.
double circleArea(double radius, double pi = PI);

// Функция rectangleArea — площадь прямоугольника со сторонами width и height.
// Бросает std::invalid_argument, если любая сторона <= 0.
double rectangleArea(double width, double height);

// Функция triangleArea — площадь треугольника по трём сторонам (формула Герона).
// Бросает std::invalid_argument, если стороны <= 0
// или не образуют треугольник.
double triangleArea(double a, double b, double c);

}  // namespace geometry

#endif  // LAB8_SRS_GEOMETRY_H
