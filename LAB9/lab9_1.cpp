// Лабораторная работа № 9, задание 1.
// Подсчёт частоты слов в тексте и поиск самого часто встречающегося слова.
//
// Используется словарь std::map: ключ — слово, значение — количество.
// std::map хранит ключи отсортированными (в отличие от Python dict,
// который сохраняет порядок добавления).

#include <iostream>
#include <map>
#include <sstream>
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

// Убирает знаки препинания с начала и конца слова.
std::string stripPunctuation(const std::string& word) {
    const std::string punctuation = ".,!?;:()\"'«»—";
    size_t begin = 0;                          // индекс первого «полезного» символа
    size_t end = word.size();                  // индекс после последнего

    // Двигаем начало вправо, пока там знак препинания.
    while (begin < end && punctuation.find(word[begin]) != std::string::npos) {
        ++begin;
    }
    // Двигаем конец влево, пока там знак препинания.
    while (end > begin && punctuation.find(word[end - 1]) != std::string::npos) {
        --end;
    }
    // substr(начало, длина) возвращает нужную часть строки.
    return word.substr(begin, end - begin);
}

// Приводит строку к нижнему регистру для латинских букв.
// Русские буквы в UTF-8 занимают 2 байта; для демонстрационного текста
// в нижнем регистре это не важно.
std::string toLowerAscii(const std::string& text) {
    std::string result = text;
    for (char& c : result) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return result;
}

int main() {
    setupRussianConsole();

    // Демонстрационный текст (слова в нижнем регистре).
    std::string text =
        "python это круто python удобен для анализа данных "
        "программирование на python это интересно";
    std::cout << "Текст: " << text << "\n";

    // std::istringstream позволяет читать слова из строки так же,
    // как std::cin читает из консоли.
    std::istringstream stream(toLowerAscii(text));
    std::map<std::string, int> frequencies;
    std::string rawWord;

    // Оператор >> читает очередное слово, разделённое пробелами.
    while (stream >> rawWord) {
        std::string word = stripPunctuation(rawWord);
        if (word.empty()) {
            continue;  // пропускаем пустые слова
        }
        frequencies[word]++;  // если слова нет, map создаст его со значением 0
    }

    std::cout << "\nЧастота слов (std::map выводит слова по алфавиту):\n";
    for (const auto& [word, count] : frequencies) {
        std::cout << "  " << word << ": " << count << "\n";
    }

    // Ищем слово с максимальной частотой.
    std::string mostCommonWord;
    int maxCount = 0;
    for (const auto& [word, count] : frequencies) {
        if (count > maxCount) {
            maxCount = count;
            mostCommonWord = word;
        }
    }

    if (!mostCommonWord.empty()) {
        std::cout << "\nСамое частое слово: «" << mostCommonWord
                  << "» (частота: " << maxCount << ")\n";
    }
    return 0;
}
