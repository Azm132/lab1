// Лабораторная работа № 8. Самостоятельная работа (СРС), задание 5.
// Реализация сортировки лямбда-выражением.

#include "sorting.h"

#include <algorithm>  // std::sort

namespace sorting {

void sortByLengthThenAlphabet(std::vector<std::string>& words) {
    // Лямбда-выражение — безымянная функция, которую можно передать в std::sort.
    // [](const std::string& a, const std::string& b) возвращает true,
    // если слово a должно стоять раньше слова b.
    std::sort(words.begin(), words.end(),
              [](const std::string& a, const std::string& b) {
                  if (a.size() != b.size()) {
                      return a.size() < b.size();  // сначала короче
                  }
                  return a < b;  // при равной длине — по алфавиту
              });
}

}  // namespace sorting
