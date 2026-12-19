// Лабораторная работа № 9, задание 4 (мини-группа, вариант 4).
// Пересечение списков.
//
// Даны два списка. Нужно найти общие элементы без учёта дубликатов,
// используя множества.
//
// В C++ нет операторов |, &, - для std::set, поэтому используются
// алгоритмы STL: std::set_intersection, std::set_union и т. д.

#include <algorithm>  // std::set_intersection
#include <iostream>
#include <iterator>   // std::inserter
#include <set>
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

// Печатает любой контейнер в формате [1, 2, 3].
template <typename Container>
void printContainer(const Container& container) {
    std::cout << "[";
    bool first = true;
    for (const auto& item : container) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << item;
        first = false;
    }
    std::cout << "]";
}

int main() {
    setupRussianConsole();

    std::vector<int> vectorA = {1, 2, 2, 3, 4, 5, 5, 6};
    std::vector<int> vectorB = {4, 5, 5, 6, 7, 2, 2, 8};

    // Строим множества из векторов. std::set автоматически:
    //   1) удаляет дубликаты;
    //   2) сортирует элементы по возрастанию.
    std::set<int> setA(vectorA.begin(), vectorA.end());
    std::set<int> setB(vectorB.begin(), vectorB.end());

    std::cout << "Список A: ";
    printContainer(vectorA);
    std::cout << "\nСписок B: ";
    printContainer(vectorB);
    std::cout << "\n\nМножество A (уникальные, отсортированы): ";
    printContainer(setA);
    std::cout << "\nМножество B (уникальные, отсортированы): ";
    printContainer(setB);
    std::cout << "\n";

    // Пересечение: элементы, которые есть и в setA, и в setB.
    // std::set_intersection записывает результат через итератор вывода.
    std::set<int> intersection;
    std::set_intersection(setA.begin(), setA.end(),
                          setB.begin(), setB.end(),
                          std::inserter(intersection, intersection.begin()));

    std::cout << "\nОбщие элементы без дубликатов (отсортированы): ";
    printContainer(intersection);
    std::cout << "\n";

    // Дополнительно показываем остальные операции над множествами.
    std::set<int> unionSet;
    std::set_union(setA.begin(), setA.end(),
                   setB.begin(), setB.end(),
                   std::inserter(unionSet, unionSet.begin()));

    std::set<int> difference;
    std::set_difference(setA.begin(), setA.end(),
                        setB.begin(), setB.end(),
                        std::inserter(difference, difference.begin()));

    std::set<int> symmetricDifference;
    std::set_symmetric_difference(setA.begin(), setA.end(),
                                  setB.begin(), setB.end(),
                                  std::inserter(symmetricDifference,
                                                symmetricDifference.begin()));

    std::cout << "\nДля сравнения:\n";
    std::cout << "  A | B (объединение):    ";
    printContainer(unionSet);
    std::cout << "\n  A - B (только из A):     ";
    printContainer(difference);
    std::cout << "\n  A ^ B (различающиеся):   ";
    printContainer(symmetricDifference);
    std::cout << "\n";

    return 0;
}
