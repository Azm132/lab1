// Лабораторная работа № 10, задание 2.
// Статистика по файлу с числами.
//
// Задача: прочитать файл с числами (по одному числу на строку) и вычислить
// их сумму, среднее арифметическое и максимум.
//
// Сборка (из папки LAB10):
//   g++ -std=c++17 -o lab10_2 lab10_2.cpp
// Запуск:
//   ./lab10_2                  (читает lab10_numbers.txt из текущей папки)
//   ./lab10_2 путь_к_файлу     (читает указанный файл)

#include <fstream>
#include <iostream>
#include <sstream>  // std::istringstream
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
}

int main(int argc, char* argv[]) {
    setupRussianConsole();

    std::string filePath = (argc > 1) ? argv[1] : "lab10_numbers.txt";
    std::cout << "Файл: " << filePath << "\n\n";

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл (не найден или нет прав)!\n";
        return 1;
    }

    int count = 0;         // количество корректных чисел
    double total = 0.0;    // сумма чисел
    double maximum = 0.0;  // максимум (инициализируем первым числом)
    bool hasNumbers = false;

    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;

        // Проверяем, что строка не пустая (состоит не только из пробелов).
        bool onlySpaces = true;
        for (unsigned char c : line) {
            if (c != ' ' && c != '\t' && c != '\r') {
                onlySpaces = false;
                break;
            }
        }
        if (onlySpaces) {
            continue;  // пустую строку пропускаем
        }

        // Пытаемся разобрать строку как число.
        std::istringstream parser(line);
        double value = 0.0;
        if (!(parser >> value)) {
            std::cout << "Предупреждение: строка " << lineNumber
                      << " (\"" << line << "\") — не число, пропущена\n";
            continue;
        }

        // Проверяем, что после числа в строке нет лишних символов.
        parser >> std::ws;  // пропускаем пробелы в конце
        if (!parser.eof()) {
            std::cout << "Предупреждение: строка " << lineNumber
                      << " (\"" << line << "\") — не число, пропущена\n";
            continue;
        }

        // Число корректное — обновляем статистику.
        if (!hasNumbers) {
            maximum = value;  // первое число задаёт начальный максимум
            hasNumbers = true;
        } else if (value > maximum) {
            maximum = value;
        }
        total += value;
        ++count;
    }
    file.close();

    if (!hasNumbers) {
        std::cout << "В файле нет чисел для анализа.\n";
        return 0;
    }

    std::cout << "Количество чисел: " << count << "\n";
    std::cout << "Сумма:            " << total << "\n";
    std::cout << "Среднее:          " << (total / count) << "\n";
    std::cout << "Максимум:         " << maximum << "\n";
    return 0;
}
