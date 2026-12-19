// Лабораторная работа № 8, задание 5 (мини-группа, вариант 4).
// Основная программа: демонстрация модуля array_utils.
//
// Сборка (из папки LAB8):
//   g++ -std=c++17 -o lab8_5 lab8_5.cpp lab8_5_array_utils.cpp
// Запуск:
//   ./lab8_5

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "lab8_5_array_utils.h"

// Подключаем windows.h только при сборке под Windows,
// чтобы код не ломался на Linux / macOS.
#ifdef _WIN32
#include <windows.h>
#endif

// Включает русский язык в консоли Windows.
void setupRussianConsole() {
#ifdef _WIN32
    // 65001 — кодовая страница UTF-8.
    // Файлы с кодом сохранены в UTF-8, поэтому и консоль переключаем на UTF-8.
    SetConsoleCP(65001);        // кодировка ВВОДА
    SetConsoleOutputCP(65001);  // кодировка ВЫВОДА
#endif
}

// Печатает вектор в формате [1, 2, 3] (как в Python).
std::string toString(const std::vector<int>& v) {
    std::string s = "[";
    for (size_t i = 0; i < v.size(); ++i) {
        s += std::to_string(v[i]);
        if (i + 1 < v.size()) {
            s += ", ";
        }
    }
    return s + "]";
}

// Считает длину строки в СИМВОЛАХ, а не в байтах.
// В UTF-8 русская буква занимает 2 байта, поэтому выравнивание по байтам
// работало бы неровно. Байты-продолжения имеют вид 10xxxxxx — их пропускаем.
size_t charCount(const std::string& s) {
    size_t count = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) {
            ++count;
        }
    }
    return count;
}

// Печатает строку вида «Название: значение» с выравниванием.
// Шаблон (template) позволяет передавать и int, и string.
template <typename T>
void show(const std::string& title, const T& value) {
    const size_t width = 40;  // ширина колонки с названием
    size_t len = charCount(title);
    size_t pad = (len < width) ? (width - len) : 0;  // сколько пробелов добавить
    std::cout << title << std::string(pad, ' ') << " " << value << "\n";
}

int main() {
    setupRussianConsole();  // самое первое действие: настроить кодировку консоли

    namespace au = array_utils;  // короткий псевдоним для пространства имён

    std::vector<int> data = {5, 2, 9, 1, 5, 6, 8, 3};
    std::cout << "Исходный массив: " << toString(data) << "\n";

    // ----- ПОИСК -----
    std::cout << "\n=== Поиск ===\n";
    show("Линейный поиск числа 9:", au::linearSearch(data, 9));           // 2
    show("Линейный поиск числа 5 (первое):", au::linearSearch(data, 5));  // 0
    show("Линейный поиск числа 100:", au::linearSearch(data, 100));       // -1

    // Для бинарного поиска сначала сортируем.
    std::vector<int> sortedData = au::bubbleSort(data);
    show("Отсортированный массив:", toString(sortedData));
    show("Бинарный поиск числа 6:", au::binarySearch(sortedData, 6));
    show("Бинарный поиск числа 7 (нет в массиве):", au::binarySearch(sortedData, 7));

    // ----- СОРТИРОВКА -----
    std::cout << "\n=== Сортировка ===\n";
    show("По возрастанию:", toString(au::bubbleSort(data)));
    show("По убыванию:", toString(au::bubbleSort(data, true)));
    show("Исходный массив не изменился:", toString(data));

    // ----- ФИЛЬТРАЦИЯ -----
    std::cout << "\n=== Фильтрация ===\n";
    show("Чётные:", toString(au::filterEven(data)));
    show("Больше 4:", toString(au::filterGreaterThan(data, 4)));
    // Своё условие через лямбду: числа, кратные 3.
    show("Кратные 3 (лямбда):",
         toString(au::filterArray(data, [](int x) { return x % 3 == 0; })));

    // ----- КРАЕВЫЕ СЛУЧАИ -----
    std::cout << "\n=== Краевые случаи ===\n";
    std::vector<int> empty;  // пустой вектор
    show("Пустой массив, линейный поиск:", au::linearSearch(empty, 1));
    show("Пустой массив, бинарный поиск:", au::binarySearch(empty, 1));
    show("Пустой массив, сортировка:", toString(au::bubbleSort(empty)));
    show("Пустой массив, фильтр:", toString(au::filterEven(empty)));
    show("Один элемент, сортировка:", toString(au::bubbleSort({42})));
    show("Нет подходящих под фильтр:", toString(au::filterGreaterThan(data, 100)));

    // Обработка исключения: бинарный поиск на неотсортированном массиве.
    try {
        au::binarySearch(data, 5);
    } catch (const std::invalid_argument& error) {
        std::cout << "Ошибка (ожидаемая): " << error.what() << "\n";
    }

    return 0;
}
