// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 2.
// Заголовочный файл модуля power: возведение числа в степень.

#ifndef LAB8_SRS_POWER_H
#define LAB8_SRS_POWER_H

// Пространство имён модуля power.
namespace powers {

// Функция recursivePower — рекурсивное возведение base в целую степень exp.
// Бросает std::invalid_argument при 0 в отрицательной степени.
double recursivePower(double base, int exp);

// Функция iterativePower — то же самое, но циклом (без рекурсии).
double iterativePower(double base, int exp);

// Функция comparePower — сравнивает рекурсивную, итеративную версии и std::pow:
// печатает значения и время работы (repeats повторов каждой функции).
void comparePower(double base, int exp, int repeats = 1000000);

}  // namespace powers

#endif  // LAB8_SRS_POWER_H
