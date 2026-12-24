// Лабораторная работа № 8, задание 5 (мини-группа, вариант 4).
// Заголовочный файл модуля для работы с массивами.
// Здесь только ОБЪЯВЛЕНИЯ функций, реализация — в lab8_5_array_utils.cpp.

#ifndef LAB8_5_ARRAY_UTILS_H  // защита от повторного включения
#define LAB8_5_ARRAY_UTILS_H

#include <functional>  // std::function — тип «функция как параметр»
#include <vector>      // std::vector — динамический массив

// Свой namespace, чтобы имена не конфликтовали с другими модулями.
namespace array_utils {

// ---------- ПОИСК ----------

// Функция linearSearch — линейный поиск: возвращает индекс первого
// вхождения target или -1, если элемента нет.
int linearSearch(const std::vector<int>& arr, int target);

// Функция isSorted — проверяет, что массив отсортирован по возрастанию.
bool isSorted(const std::vector<int>& arr);

// Функция binarySearch — бинарный поиск (массив должен быть отсортирован).
// Бросает std::invalid_argument, если массив не отсортирован.
int binarySearch(const std::vector<int>& arr, int target);

// ---------- СОРТИРОВКА ----------

// Функция bubbleSort — сортировка пузырьком. Возвращает новую копию,
// исходный вектор не меняется. reverse = true — по убыванию (по умолчанию false).
std::vector<int> bubbleSort(const std::vector<int>& arr, bool reverse = false);

// ---------- ФИЛЬТРАЦИЯ ----------

// Функция filterArray — общий фильтр: condition — любая функция/лямбда int -> bool.
std::vector<int> filterArray(const std::vector<int>& arr,
                             const std::function<bool(int)>& condition);

// Функция filterEven — оставляет только чётные числа.
std::vector<int> filterEven(const std::vector<int>& arr);

// Функция filterGreaterThan — оставляет только числа строго больше limit.
std::vector<int> filterGreaterThan(const std::vector<int>& arr, int limit);

}  // namespace array_utils

#endif  // LAB8_5_ARRAY_UTILS_H
