// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 5.
// Заголовочный файл модуля sorting: сортировка строк лямбда-выражением.

#ifndef LAB8_SRS_SORTING_H
#define LAB8_SRS_SORTING_H

#include <string>
#include <vector>

namespace sorting {

// Сортирует слова по длине, а при равной длине — по алфавиту.
// Сравнение задаётся лямбда-выражением внутри std::sort.
void sortByLengthThenAlphabet(std::vector<std::string>& words);

}  // namespace sorting

#endif  // LAB8_SRS_SORTING_H
