// Лабораторная работа № 8, задание 5 (мини-группа, вариант 4).
// Реализация модуля для работы с массивами: поиск, сортировка, фильтрация.

#include "lab8_5_array_utils.h"

#include <stdexcept>  // std::invalid_argument
#include <utility>    // std::swap

namespace array_utils {

// ---------------------------------------------------------------------------
// ПОИСК
// ---------------------------------------------------------------------------

int linearSearch(const std::vector<int>& arr, int target) {
    // Идём слева направо и сравниваем каждый элемент с искомым.
    for (size_t i = 0; i < arr.size(); ++i) {
        if (arr[i] == target) {
            return static_cast<int>(i);  // нашли — возвращаем индекс
        }
    }
    return -1;  // не нашли (в том числе если вектор пустой)
}

bool isSorted(const std::vector<int>& arr) {
    // Если хоть одна пара соседних элементов идёт «не по порядку» — не отсортирован.
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

int binarySearch(const std::vector<int>& arr, int target) {
    // Краевой случай: на неотсортированном массиве результат был бы неверным.
    if (!isSorted(arr)) {
        throw std::invalid_argument("Бинарный поиск требует отсортированный массив");
    }

    int low = 0;                                   // левая граница
    int high = static_cast<int>(arr.size()) - 1;   // правая граница (-1 для пустого)

    while (low <= high) {
        // Так записывать середину безопаснее, чем (low + high) / 2:
        // нет риска переполнения int на очень больших массивах.
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;        // нашли
        } else if (arr[mid] < target) {
            low = mid + 1;     // искомое правее — отбрасываем левую половину
        } else {
            high = mid - 1;    // искомое левее — отбрасываем правую половину
        }
    }
    return -1;  // элемента нет
}

// ---------------------------------------------------------------------------
// СОРТИРОВКА
// ---------------------------------------------------------------------------

std::vector<int> bubbleSort(const std::vector<int>& arr, bool reverse) {
    std::vector<int> result = arr;  // копия: исходный вектор не трогаем
    size_t n = result.size();

    // Каждый проход «поднимает» самый большой (или маленький) элемент в конец.
    for (size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;  // были ли обмены на этом проходе
        for (size_t j = 0; j + 1 < n - i; ++j) {
            // Условие обмена зависит от направления сортировки.
            bool needSwap = reverse ? (result[j] < result[j + 1])
                                    : (result[j] > result[j + 1]);
            if (needSwap) {
                std::swap(result[j], result[j + 1]);  // обмен значений
                swapped = true;
            }
        }
        // Обменов не было — массив уже отсортирован, выходим раньше.
        if (!swapped) {
            break;
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// ФИЛЬТРАЦИЯ
// ---------------------------------------------------------------------------

std::vector<int> filterArray(const std::vector<int>& arr,
                             const std::function<bool(int)>& condition) {
    std::vector<int> result;
    for (int x : arr) {
        if (condition(x)) {  // вызываем переданную функцию-условие
            result.push_back(x);
        }
    }
    return result;
}

std::vector<int> filterEven(const std::vector<int>& arr) {
    // Лямбда-выражение: [](параметры) { тело }.
    return filterArray(arr, [](int x) { return x % 2 == 0; });
}

std::vector<int> filterGreaterThan(const std::vector<int>& arr, int limit) {
    // [limit] — «захват» переменной limit внутрь лямбды по значению.
    return filterArray(arr, [limit](int x) { return x > limit; });
}

}  // namespace array_utils
