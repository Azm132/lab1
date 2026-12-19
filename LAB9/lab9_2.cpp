// Лабораторная работа № 9, задание 2.
// Поиск уникальных IP-адресов в списке логов (с дубликатами)
// и их сортировка.
//
// std::set сразу решает обе задачи: хранит только уникальные элементы
// и поддерживает их отсортированными по возрастанию.

#include <iostream>
#include <set>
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

int main() {
    setupRussianConsole();

    // Список IP-адресов из условных логов (есть повторы).
    std::vector<std::string> ips = {
        "192.168.1.5",
        "10.0.0.12",
        "192.168.1.5",
        "172.16.0.3",
        "10.0.0.12",
        "8.8.8.8",
        "192.168.1.10",
        "10.0.0.1",
        "8.8.8.8",
        "172.16.0.3",
    };

    std::cout << "Исходный список IP (с дубликатами):\n";
    for (const std::string& ip : ips) {
        std::cout << "  " << ip << "\n";
    }
    std::cout << "Всего записей: " << ips.size() << "\n";

    // std::set автоматически:
    //   1) игнорирует повторяющиеся значения;
    //   2) хранит элементы в отсортированном порядке.
    // Конструктор с двумя итераторами копирует элементы из вектора.
    std::set<std::string> uniqueIps(ips.begin(), ips.end());

    std::cout << "\nУникальные IP-адреса (отсортированы):\n";
    for (const std::string& ip : uniqueIps) {
        std::cout << "  " << ip << "\n";
    }
    std::cout << "Уникальных адресов: " << uniqueIps.size() << "\n";

    // Примечание: std::set<std::string> сортирует лексикографически,
    // поэтому "10.0.0.1" идёт раньше "8.8.8.8" (как и sorted() в Python).
    return 0;
}
