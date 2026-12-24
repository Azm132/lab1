// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 3.
// Разбиение списка на подсписки заданного размера (аналог batch_generator).
//
// Сборка: g++ -std=c++17 -o lab9_srs_3 lab9_srs_3.cpp

#include <algorithm>  // std::min
#include <iostream>   // std::cout — вывод в консоль
#include <stdexcept>  // std::invalid_argument
#include <vector>     // std::vector — списки

#ifdef _WIN32
#include <windows.h>  // для настройки кодировки консоли Windows
#endif

// Функция setupRussianConsole — включает UTF-8 в консоли Windows,
// чтобы русский текст выводился верно. Ничего не возвращает.
void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);        // кодировка ввода — UTF-8
    SetConsoleOutputCP(65001);  // кодировка вывода — UTF-8
#endif
}

// Функция splitIntoChunks — возвращает вектор подсписков длины size.
// Последний подсписок может быть короче, если элементов не хватает.
// При size == 0 бросает std::invalid_argument.
std::vector<std::vector<int>> splitIntoChunks(const std::vector<int>& data,
                                              std::size_t size) {
    // Размер подсписка не может быть нулевым.
    if (size == 0) {
        throw std::invalid_argument("Размер подсписка должен быть больше нуля");
    }
    std::vector<std::vector<int>> chunks;  // результат — список подсписков
    // Идём по исходному списку с шагом size.
    for (std::size_t i = 0; i < data.size(); i += size) {
        // Длина очередного куска: size или остаток в конце.
        std::size_t length = std::min(size, data.size() - i);
        // Итератор на начало куска.
        auto first = data.begin() + static_cast<std::ptrdiff_t>(i);
        // Конструктор копирует элементы из диапазона [first, first + length).
        chunks.emplace_back(first, first + static_cast<std::ptrdiff_t>(length));
    }
    return chunks;  // возвращаем список подсписков
}

// Функция printChunks — печатает подсписки в виде [[...], [...]].
// Ничего не возвращает.
void printChunks(const std::vector<std::vector<int>>& chunks) {
    std::cout << "[";  // открывающая скобка внешнего списка
    // Перебираем подсписки.
    for (std::size_t i = 0; i < chunks.size(); ++i) {
        std::cout << "[";  // открывающая скобка подсписка
        // Перебираем элементы подсписка.
        for (std::size_t j = 0; j < chunks[i].size(); ++j) {
            std::cout << chunks[i][j];  // печатаем элемент
            // Запятую ставим между элементами подсписка.
            if (j + 1 < chunks[i].size()) {
                std::cout << ", ";
            }
        }
        std::cout << "]";  // закрывающая скобка подсписка
        // Запятую ставим между подсписками.
        if (i + 1 < chunks.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";  // закрывающая скобка внешнего списка и перевод строки
}

// Функция main — точка входа: показывает разбиение списка на части
// разного размера и обработку ошибки. Возвращает 0.
int main() {
    setupRussianConsole();  // включаем русский вывод
    // Исходный список из 10 чисел.
    std::vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::cout << "Исходный список: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]\n";

    // Разбиваем на подсписки по 3 элемента.
    std::cout << "\nРазмер подсписка 3: ";
    printChunks(splitIntoChunks(data, 3));

    // Разбиваем на подсписки по 4 элемента.
    std::cout << "Размер подсписка 4: ";
    printChunks(splitIntoChunks(data, 4));

    // Проверяем, что размер 0 вызывает исключение.
    std::cout << "\nПроверка ошибки (размер 0):\n";
    try {
        splitIntoChunks(data, 0);  // должен бросить invalid_argument
    } catch (const std::invalid_argument& error) {
        // Ловим исключение и печатаем его текст.
        std::cout << "  Ошибка: " << error.what() << "\n";
    }
    return 0;  // успешное завершение программы
}
