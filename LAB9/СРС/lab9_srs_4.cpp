// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 4.
// Инверсия словаря (std::map): значение становится ключом,
// а ключи собираются в вектор. Дубликаты значений учитываются.
//
// Сборка: g++ -std=c++17 -o lab9_srs_4 lab9_srs_4.cpp

#include <iostream>
#include <map>
#include <string>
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

// Меняет местами ключи и значения.
// Если одно значение встречается у нескольких ключей,
// оно получит вектор из этих ключей.
std::map<std::string, std::vector<std::string>> invertDictionary(
    const std::map<std::string, std::string>& source) {
    std::map<std::string, std::vector<std::string>> result;
    for (const auto& [key, value] : source) {
        result[value].push_back(key);  // ключи сохраняются по одному
    }
    return result;
}

int main() {
    setupRussianConsole();

    std::map<std::string, std::string> source = {
        {"a", "1"}, {"b", "2"}, {"c", "1"}, {"d", "3"}, {"e", "2"}};

    std::cout << "Исходный словарь:\n";
    for (const auto& [key, value] : source) {
        std::cout << "  " << key << ": " << value << "\n";
    }

    auto inverted = invertDictionary(source);
    std::cout << "\nИнвертированный словарь:\n";
    for (const auto& [value, keys] : inverted) {
        std::cout << "  " << value << ": [";
        for (std::size_t i = 0; i < keys.size(); ++i) {
            std::cout << keys[i];
            if (i + 1 < keys.size()) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
    }
    return 0;
}
