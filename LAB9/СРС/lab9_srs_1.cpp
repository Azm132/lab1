// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 1.
// «Инвентарь»: словарь std::map хранит товар и его количество.
//
// Сборка: g++ -std=c++17 -o lab9_srs_1 lab9_srs_1.cpp

#include <iostream>  // std::cout — вывод в консоль
#include <map>       // std::map — словарь «товар -> количество»
#include <string>    // std::string — строки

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

// Словарь: ключ — название товара, значение — количество.
using Inventory = std::map<std::string, int>;

// Функция addItem — добавляет товар в инвентарь. Если товар уже есть,
// количество увеличивается. Ничего не возвращает.
void addItem(Inventory& inventory, const std::string& name, int quantity) {
    // Количество должно быть положительным.
    if (quantity <= 0) {
        std::cout << "  Нельзя добавить неположительное количество\n";
        return;  // ничего не меняем
    }
    inventory[name] += quantity;  // оператор [] создаёт запись, если её нет
    // Печатаем сообщение о добавлении.
    std::cout << "  Добавлено: " << name << " +" << quantity << "\n";
}

// Функция removeItem — удаляет товар целиком или уменьшает его количество.
// Возвращает true при успехе и false, если товара нет или количество <= 0.
bool removeItem(Inventory& inventory, const std::string& name, int quantity) {
    auto it = inventory.find(name);  // ищем товар в словаре
    // Если товара нет или количество некорректно — сообщаем о неудаче.
    if (it == inventory.end() || quantity <= 0) {
        return false;  // товара нет или количество некорректно
    }
    // Если списываем не меньше, чем есть, — удаляем товар полностью.
    if (quantity >= it->second) {
        inventory.erase(it);  // удаляем товар полностью
    } else {
        // Иначе просто уменьшаем количество.
        it->second -= quantity;
    }
    return true;  // операция выполнена
}

// Функция updateQuantity — устанавливает новое количество товара.
// Возвращает true при успехе и false, если товара нет.
bool updateQuantity(Inventory& inventory, const std::string& name, int quantity) {
    auto it = inventory.find(name);  // ищем товар по названию
    // Обновлять можно только существующий товар.
    if (it == inventory.end()) {
        return false;  // обновлять можно только существующий товар
    }
    // Если новое количество неположительное — удаляем товар.
    if (quantity <= 0) {
        inventory.erase(it);  // нулевое количество — удаляем товар
    } else {
        // Иначе записываем новое количество.
        it->second = quantity;
    }
    return true;  // операция выполнена
}

// Функция printInventory — печатает весь инвентарь
// (std::map хранит товары по алфавиту). Ничего не возвращает.
void printInventory(const Inventory& inventory) {
    std::cout << "Инвентарь:\n";
    // Пустой инвентарь отмечаем отдельно.
    if (inventory.empty()) {
        std::cout << "  (пусто)\n";
        return;  // печатать больше нечего
    }
    // Перебираем все пары «товар — количество».
    for (const auto& [name, quantity] : inventory) {
        // Печатаем товар и количество.
        std::cout << "  " << name << ": " << quantity << " шт.\n";
    }
}

// Функция main — точка входа: демонстрирует добавление, обновление, удаление
// и вывод инвентаря. Возвращает 0.
int main() {
    setupRussianConsole();  // включаем русский вывод
    Inventory inventory;    // пустой инвентарь

    // Добавляем товары.
    addItem(inventory, "яблоки", 10);   // 10 яблок
    addItem(inventory, "бананы", 5);    // 5 бананов
    addItem(inventory, "молоко", 2);    // 2 молока
    addItem(inventory, "яблоки", 4);    // товар уже есть — количество сложится

    // Обновляем количество молока на 3.
    std::cout << "\nОбновление количества: молоко = 3 -> "
              << (updateQuantity(inventory, "молоко", 3) ? "готово" : "ошибка") << "\n";
    // Уменьшаем количество бананов на 2.
    std::cout << "Удаление: бананы -2 -> "
              << (removeItem(inventory, "бананы", 2) ? "готово" : "ошибка") << "\n";
    // Удаляем молоко полностью (списываем больше, чем есть).
    std::cout << "Удаление всего товара: молоко -> "
              << (removeItem(inventory, "молоко", 100) ? "готово" : "ошибка") << "\n";
    // Пытаемся удалить товар, которого нет.
    std::cout << "Попытка удалить отсутствующий товар -> "
              << (removeItem(inventory, "хлеб", 1) ? "готово" : "товар не найден") << "\n";

    std::cout << "\n";
    // Печатаем итоговый инвентарь.
    printInventory(inventory);
    return 0;  // успешное завершение программы
}
