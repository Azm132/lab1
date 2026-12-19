// Лабораторная работа № 10, задание 1.
// Чтение файла и фильтрация строк.
//
// Задача: прочитать текстовый файл и вывести только те строки,
// которые содержат слово "ERROR".
//
// Сборка (из папки LAB10):
//   g++ -std=c++17 -o lab10_1 lab10_1.cpp
// Запуск:
//   ./lab10_1                 (читает lab10_app.log из текущей папки)
//   ./lab10_1 путь_к_файлу    (читает указанный файл)

#include <fstream>   // std::ifstream
#include <iostream>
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

    // Если путь передан аргументом командной строки — используем его,
    // иначе читаем lab10_app.log из текущей рабочей папки.
    std::string filePath = (argc > 1) ? argv[1] : "lab10_app.log";
    std::cout << "Файл: " << filePath << "\n\n";

    // Открываем файл для чтения. ifstream по умолчанию открывает в режиме чтения.
    std::ifstream file(filePath);
    // Обязательно проверяем, что файл открылся (существует и доступен).
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл (не найден или нет прав)!\n";
        return 1;
    }

    std::string line;
    int lineNumber = 0;  // номер текущей строки
    int found = 0;       // количество найденных строк с ERROR

    // std::getline читает строку до символа '\n' и возвращает false в конце файла.
    while (std::getline(file, line)) {
        ++lineNumber;
        // find возвращает позицию подстроки или std::string::npos, если её нет.
        if (line.find("ERROR") != std::string::npos) {
            std::cout << lineNumber << ": " << line << "\n";
            ++found;
        }
    }
    // Файл закроется автоматически при выходе из области видимости,
    // но можно закрыть явно.
    file.close();

    if (found == 0) {
        std::cout << "Строк со словом ERROR не найдено.\n";
    } else {
        std::cout << "\nНайдено строк с ERROR: " << found << "\n";
    }
    return 0;
}
