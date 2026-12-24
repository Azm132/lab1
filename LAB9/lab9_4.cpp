// Лабораторная работа № 9, задание 4 (мини-группа, вариант 4).
// Пересечение списков.
//
// Даны два списка. Нужно найти общие элементы без учёта дубликатов,
// используя множества.
//
// В C++ нет операторов |, &, - для std::set, поэтому используются
// алгоритмы STL: std::set_intersection, std::set_union и т. д.

#include <algorithm>  // std::set_intersection и другие операции над множествами
#include <iostream>   // std::cout — вывод в консоль
#include <iterator>   // std::inserter — итератор вставки
#include <set>        // std::set — множество
#include <vector>     // std::vector — исходные списки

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

// Функция printContainer — печатает любой контейнер в формате [1, 2, 3].
// Шаблон позволяет печатать и vector, и set.
template <typename Container>
void printContainer(const Container& container) {
    std::cout << "[";        // открывающая скобка
    bool first = true;       // флаг первого элемента (для запятых)
    // Перебираем все элементы контейнера.
    for (const auto& item : container) {
        // Запятую ставим перед каждым элементом, кроме первого.
        if (!first) {
            std::cout << ", ";
        }
        // Печатаем сам элемент.
        std::cout << item;
        first = false;  // следующие элементы уже не первые
    }
    std::cout << "]";  // закрывающая скобка
}

// Функция main — точка входа: строит множества из двух списков и находит
// их пересечение и другие операции. Возвращает 0.
int main() {
    setupRussianConsole();  // включаем русский вывод

    // Первый список с дубликатами.
    std::vector<int> vectorA = {1, 2, 2, 3, 4, 5, 5, 6};
    // Второй список с дубликатами.
    std::vector<int> vectorB = {4, 5, 5, 6, 7, 2, 2, 8};

    // Строим множества из векторов. std::set автоматически:
    //   1) удаляет дубликаты;
    //   2) сортирует элементы по возрастанию.
    std::set<int> setA(vectorA.begin(), vectorA.end());
    std::set<int> setB(vectorB.begin(), vectorB.end());

    // Печатаем исходный список A.
    std::cout << "Список A: ";
    printContainer(vectorA);
    // Печатаем исходный список B.
    std::cout << "\nСписок B: ";
    printContainer(vectorB);
    // Печатаем множество A (уникальные, отсортированные).
    std::cout << "\n\nМножество A (уникальные, отсортированы): ";
    printContainer(setA);
    // Печатаем множество B.
    std::cout << "\nМножество B (уникальные, отсортированы): ";
    printContainer(setB);
    std::cout << "\n";

    // Пересечение: элементы, которые есть и в setA, и в setB.
    // std::set_intersection записывает результат через итератор вывода.
    std::set<int> intersection;  // сюда попадёт пересечение
    std::set_intersection(setA.begin(), setA.end(),
                          setB.begin(), setB.end(),
                          std::inserter(intersection, intersection.begin()));

    // Печатаем пересечение.
    std::cout << "\nОбщие элементы без дубликатов (отсортированы): ";
    printContainer(intersection);
    std::cout << "\n";

    // Дополнительно показываем остальные операции над множествами.
    std::set<int> unionSet;  // объединение
    std::set_union(setA.begin(), setA.end(),
                   setB.begin(), setB.end(),
                   std::inserter(unionSet, unionSet.begin()));

    std::set<int> difference;  // разность A - B
    std::set_difference(setA.begin(), setA.end(),
                        setB.begin(), setB.end(),
                        std::inserter(difference, difference.begin()));

    std::set<int> symmetricDifference;  // симметричная разность A ^ B
    std::set_symmetric_difference(setA.begin(), setA.end(),
                                  setB.begin(), setB.end(),
                                  std::inserter(symmetricDifference,
                                                symmetricDifference.begin()));

    // Печатаем результаты остальных операций.
    std::cout << "\nДля сравнения:\n";
    // Объединение множеств.
    std::cout << "  A | B (объединение):    ";
    printContainer(unionSet);
    // Разность множеств: только элементы A.
    std::cout << "\n  A - B (только из A):     ";
    printContainer(difference);
    // Симметричная разность: элементы, которые есть только в одном множестве.
    std::cout << "\n  A ^ B (различающиеся):   ";
    printContainer(symmetricDifference);
    std::cout << "\n";

    return 0;  // успешное завершение программы
}
