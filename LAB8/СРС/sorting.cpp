// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 5.
// Реализация сортировки лямбда-выражением.

#include "sorting.h"  // подключаем объявления модуля

#include <algorithm>  // std::sort

// Реализация находится в пространстве имён sorting.
namespace sorting {

// Функция sortByLengthThenAlphabet — сортирует вектор слов по длине,
// а при равной длине — по алфавиту. Изменяет переданный вектор на месте.
void sortByLengthThenAlphabet(std::vector<std::string>& words) {
    // Лямбда-выражение — безымянная функция, которую можно передать в std::sort.
    // [](const std::string& a, const std::string& b) возвращает true,
    // если слово a должно стоять раньше слова b.
    std::sort(words.begin(), words.end(),
              [](const std::string& a, const std::string& b) {
                  // Сначала сравниваем длины слов.
                  if (a.size() != b.size()) {
                      return a.size() < b.size();  // сначала короче
                  }
                  // При равной длине сравниваем слова по алфавиту.
                  return a < b;  // при равной длине — по алфавиту
              });
}

}  // namespace sorting
