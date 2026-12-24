// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 4.
// Инверсия словаря (std::map): значение становится ключом,
// а ключи собираются в вектор. Дубликаты значений учитываются.
//
// Сборка: g++ -std=c++17 -o lab9_srs_4 lab9_srs_4.cpp

#include <iostream>  // std::cout — вывод в консоль
#include <map>       // std::map — словарь
#include <string>    // std::string — строки
#include <vector>    // std::vector — вектор ключей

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

// Функция invertDictionary — меняет местами ключи и значения словаря.
// Если одно значение встречается у нескольких ключей,
// оно получит вектор из этих ключей.
std::map<std::string, std::vector<std::string>> invertDictionary(
    const std::map<std::string, std::string>& source) {
    std::map<std::string, std::vector<std::string>> result;  // новый словарь
    // Перебираем все пары «ключ — значение» исходного словаря.
    for (const auto& [key, value] : source) {
        result[value].push_back(key);  // ключи сохраняются по одному
    }
    return result;  // возвращаем инвертированный словарь
}

// Функция main — точка входа: инвертирует демонстрационный словарь
// и печатает исходный и новый словари. Возвращает 0.
int main() {
    setupRussianConsole();  // включаем русский вывод

    // Исходный словарь с повторяющимися значениями.
    std::map<std::string, std::string> source = {
        {"a", "1"}, {"b", "2"}, {"c", "1"}, {"d", "3"}, {"e", "2"}};

    // Печатаем исходный словарь.
    std::cout << "Исходный словарь:\n";
    for (const auto& [key, value] : source) {
        std::cout << "  " << key << ": " << value << "\n";
    }

    // Инвертируем словарь.
    auto inverted = invertDictionary(source);
    // Печатаем инвертированный словарь.
    std::cout << "\nИнвертированный словарь:\n";
    for (const auto& [value, keys] : inverted) {
        // Печатаем значение (теперь это ключ) и список ключей.
        std::cout << "  " << value << ": [";
        // Перебираем ключи для этого значения.
        for (std::size_t i = 0; i < keys.size(); ++i) {
            std::cout << keys[i];  // печатаем ключ
            // Запятую ставим между ключами.
            if (i + 1 < keys.size()) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
    }
    return 0;  // успешное завершение программы
}
