// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 3.
// Разбиение списка на подсписки заданного размера (аналог batch_generator).
//
// Сборка: g++ -std=c++17 -o lab9_srs_3 lab9_srs_3.cpp

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
}

// Возвращает вектор подсписков длины size.
// Последний подсписок может быть короче, если элементов не хватает.
std::vector<std::vector<int>> splitIntoChunks(const std::vector<int>& data,
                                              std::size_t size) {
    if (size == 0) {
        throw std::invalid_argument("Размер подсписка должен быть больше нуля");
    }
    std::vector<std::vector<int>> chunks;
    for (std::size_t i = 0; i < data.size(); i += size) {
        std::size_t length = std::min(size, data.size() - i);
        auto first = data.begin() + static_cast<std::ptrdiff_t>(i);
        // Конструктор копирует элементы из диапазона [first, first + length).
        chunks.emplace_back(first, first + static_cast<std::ptrdiff_t>(length));
    }
    return chunks;
}

// Печатает подсписки в виде [[...], [...]].
void printChunks(const std::vector<std::vector<int>>& chunks) {
    std::cout << "[";
    for (std::size_t i = 0; i < chunks.size(); ++i) {
        std::cout << "[";
        for (std::size_t j = 0; j < chunks[i].size(); ++j) {
            std::cout << chunks[i][j];
            if (j + 1 < chunks[i].size()) {
                std::cout << ", ";
            }
        }
        std::cout << "]";
        if (i + 1 < chunks.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]\n";
}

int main() {
    setupRussianConsole();
    std::vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::cout << "Исходный список: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]\n";

    std::cout << "\nРазмер подсписка 3: ";
    printChunks(splitIntoChunks(data, 3));

    std::cout << "Размер подсписка 4: ";
    printChunks(splitIntoChunks(data, 4));

    std::cout << "\nПроверка ошибки (размер 0):\n";
    try {
        splitIntoChunks(data, 0);
    } catch (const std::invalid_argument& error) {
        std::cout << "  Ошибка: " << error.what() << "\n";
    }
    return 0;
}
