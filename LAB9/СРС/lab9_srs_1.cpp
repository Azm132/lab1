// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 1.
// «Инвентарь»: словарь std::map хранит товар и его количество.
//
// Сборка: g++ -std=c++17 -o lab9_srs_1 lab9_srs_1.cpp

#include <iostream>
#include <map>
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

// Словарь: ключ — название товара, значение — количество.
using Inventory = std::map<std::string, int>;

// Добавляет товар. Если товар уже есть, количество увеличивается.
void addItem(Inventory& inventory, const std::string& name, int quantity) {
    if (quantity <= 0) {
        std::cout << "  Нельзя добавить неположительное количество\n";
        return;
    }
    inventory[name] += quantity;  // оператор [] создаёт запись, если её нет
    std::cout << "  Добавлено: " << name << " +" << quantity << "\n";
}

// Удаляет товар целиком или уменьшает его количество.
bool removeItem(Inventory& inventory, const std::string& name, int quantity) {
    auto it = inventory.find(name);
    if (it == inventory.end() || quantity <= 0) {
        return false;  // товара нет или количество некорректно
    }
    if (quantity >= it->second) {
        inventory.erase(it);  // удаляем товар полностью
    } else {
        it->second -= quantity;
    }
    return true;
}

// Устанавливает новое количество товара (обновление).
bool updateQuantity(Inventory& inventory, const std::string& name, int quantity) {
    auto it = inventory.find(name);
    if (it == inventory.end()) {
        return false;  // обновлять можно только существующий товар
    }
    if (quantity <= 0) {
        inventory.erase(it);  // нулевое количество — удаляем товар
    } else {
        it->second = quantity;
    }
    return true;
}

// Печатает весь инвентарь (std::map хранит товары по алфавиту).
void printInventory(const Inventory& inventory) {
    std::cout << "Инвентарь:\n";
    if (inventory.empty()) {
        std::cout << "  (пусто)\n";
        return;
    }
    for (const auto& [name, quantity] : inventory) {
        std::cout << "  " << name << ": " << quantity << " шт.\n";
    }
}

int main() {
    setupRussianConsole();
    Inventory inventory;

    addItem(inventory, "яблоки", 10);
    addItem(inventory, "бананы", 5);
    addItem(inventory, "молоко", 2);
    addItem(inventory, "яблоки", 4);  // товар уже есть — количество сложится

    std::cout << "\nОбновление количества: молоко = 3 -> "
              << (updateQuantity(inventory, "молоко", 3) ? "готово" : "ошибка") << "\n";
    std::cout << "Удаление: бананы -2 -> "
              << (removeItem(inventory, "бананы", 2) ? "готово" : "ошибка") << "\n";
    std::cout << "Удаление всего товара: молоко -> "
              << (removeItem(inventory, "молоко", 100) ? "готово" : "ошибка") << "\n";
    std::cout << "Попытка удалить отсутствующий товар -> "
              << (removeItem(inventory, "хлеб", 1) ? "готово" : "товар не найден") << "\n";

    std::cout << "\n";
    printInventory(inventory);
    return 0;
}
