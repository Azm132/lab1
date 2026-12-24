// Лабораторная работа № 9, задание 1.
// Подсчёт частоты слов в тексте и поиск самого часто встречающегося слова.
//
// Используется словарь std::map: ключ — слово, значение — количество.
// std::map хранит ключи отсортированными (в отличие от Python dict,
// который сохраняет порядок добавления).

#include <iostream>  // std::cout — вывод в консоль
#include <map>       // std::map — словарь «слово -> количество»
#include <sstream>   // std::istringstream — чтение слов из строки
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

// Функция stripPunctuation — убирает знаки препинания с начала и конца слова.
// Возвращает очищенное слово.
std::string stripPunctuation(const std::string& word) {
    const std::string punctuation = ".,!?;:()\"'«»—";  // список знаков препинания
    size_t begin = 0;                  // индекс первого «полезного» символа
    size_t end = word.size();          // индекс после последнего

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

// Функция toLowerAscii — приводит строку к нижнему регистру для латинских букв.
// Русские буквы в UTF-8 занимают 2 байта; для демонстрационного текста
// в нижнем регистре это не важно.
std::string toLowerAscii(const std::string& text) {
    std::string result = text;  // копия строки, которую будем менять
    // Перебираем все символы строки по ссылке.
    for (char& c : result) {
        // Если символ — заглавная латинская буква — переводим в строчную.
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return result;  // возвращаем строку в нижнем регистре
}

// Функция main — точка входа: считает частоту слов в тексте и находит
// самое частое слово. Возвращает 0.
int main() {
    setupRussianConsole();  // включаем правильный русский вывод

    // Демонстрационный текст (слова в нижнем регистре).
    std::string text =
        "python это круто python удобен для анализа данных "
        "программирование на python это интересно";
    // Печатаем исходный текст.
    std::cout << "Текст: " << text << "\n";

    // std::istringstream позволяет читать слова из строки так же,
    // как std::cin читает из консоли.
    std::istringstream stream(toLowerAscii(text));
    std::map<std::string, int> frequencies;  // словарь частото слов
    std::string rawWord;                     // очередное прочитанное слово

    // Оператор >> читает очередное слово, разделённое пробелами.
    while (stream >> rawWord) {
        std::string word = stripPunctuation(rawWord);  // убираем знаки препинания
        // Пустые слова (состоящие только из знаков) пропускаем.
        if (word.empty()) {
            continue;  // пропускаем пустые слова
        }
        frequencies[word]++;  // если слова нет, map создаст его со значением 0
    }

    // Печатаем частоту каждого слова (std::map выводит ключи по алфавиту).
    std::cout << "\nЧастота слов (std::map выводит слова по алфавиту):\n";
    for (const auto& [word, count] : frequencies) {
        // Печатаем слово и количество его вхождений.
        std::cout << "  " << word << ": " << count << "\n";
    }

    // Ищем слово с максимальной частотой.
    std::string mostCommonWord;  // самое частое слово
    int maxCount = 0;            // его частота
    // Проходим по всем парам «слово — частота».
    for (const auto& [word, count] : frequencies) {
        // Если текущая частота больше максимальной — запоминаем слово.
        if (count > maxCount) {
            maxCount = count;
            mostCommonWord = word;
        }
    }

    // Если словарь не пустой — печатаем самое частое слово.
    if (!mostCommonWord.empty()) {
        std::cout << "\nСамое частое слово: «" << mostCommonWord
                  << "» (частота: " << maxCount << ")\n";
    }
    return 0;  // успешное завершение программы
}
