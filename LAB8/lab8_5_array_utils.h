// Лабораторная работа № 8, задание 5 (мини-группа, вариант 4).
// Заголовочный файл модуля для работы с массивами.
// Здесь только ОБЪЯВЛЕНИЯ функций, реализация — в lab8_5_array_utils.cpp.

#ifndef LAB8_5_ARRAY_UTILS_H  // защита от повторного включения
#define LAB8_5_ARRAY_UTILS_H

#include <functional>
#include <vector>

// Свой namespace, чтобы имена не конфликтовали с другими модулями.
namespace array_utils {

// ---------- ПОИСК ----------

// Линейный поиск: индекс первого вхождения или -1.
int linearSearch(const std::vector<int>& arr, int target);

// Проверка, что массив отсортирован по возрастанию.
bool isSorted(const std::vector<int>& arr);

// Бинарный поиск (массив должен быть отсортирован).
// Бросает std::invalid_argument, если массив не отсортирован.
int binarySearch(const std::vector<int>& arr, int target);

// ---------- СОРТИРОВКА ----------

// Сортировка пузырьком. Возвращает новую копию, исходный вектор не меняется.
// reverse = true — по убыванию (параметр по умолчанию false).
std::vector<int> bubbleSort(const std::vector<int>& arr, bool reverse = false);

// ---------- ФИЛЬТРАЦИЯ ----------

// Общий фильтр: condition — любая функция/лямбда int -> bool.
std::vector<int> filterArray(const std::vector<int>& arr,
                             const std::function<bool(int)>& condition);

// Только чётные числа.
std::vector<int> filterEven(const std::vector<int>& arr);

// Только числа строго больше limit.
std::vector<int> filterGreaterThan(const std::vector<int>& arr, int limit);

}  // namespace array_utils

#endif  // LAB8_5_ARRAY_UTILS_H
