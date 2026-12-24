// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 2.
// Общие слова двух текстов (пересечение множеств).
//
// Сборка: g++ -std=c++17 -o lab9_srs_2 lab9_srs_2.cpp

#include <algorithm>       // std::sort
#include <iostream>        // std::cout — вывод в консоль
#include <sstream>         // std::istringstream — чтение слов из строки
#include <string>          // std::string — строки
#include <unordered_set>   // std::unordered_set — множество уникальных слов
#include <vector>          // std::vector — для сортировки результата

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
    const std::string punctuation = ".,!?;:()\"'«»—";  // знаки препинания
    std::size_t begin = 0;             // индекс первого полезного символа
    std::size_t end = word.size();     // индекс после последнего полезного
    // Двигаем начало вправо, пока там знак препинания.
    while (begin < end && punctuation.find(word[begin]) != std::string::npos) {
        ++begin;
    }
    // Двигаем конец влево, пока там знак препинания.
    while (end > begin && punctuation.find(word[end - 1]) != std::string::npos) {
        --end;
    }
    // Возвращаем вырезанную часть строки.
    return word.substr(begin, end - begin);
}

// Функция toLowerAscii — приводит латинские буквы к нижнему регистру.
// Русские буквы в UTF-8 состоят из двух байт и здесь не меняются.
std::string toLowerAscii(const std::string& text) {
    std::string result = text;  // копия строки
    // Перебираем все символы строки.
    for (char& c : result) {
        // Заглавную латинскую букву переводим в строчную.
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return result;  // возвращаем результат
}

// Функция makeWordSet — превращает текст в множество уникальных слов.
// Слова приводятся к нижнему регистру и очищаются от знаков препинания.
std::unordered_set<std::string> makeWordSet(const std::string& text) {
    std::unordered_set<std::string> words;  // множество уникальных слов
    // Поток для чтения слов из строки (как std::cin, только из текста).
    std::istringstream stream(toLowerAscii(text));
    std::string rawWord;  // очередное прочитанное слово
    // Читаем слова, разделённые пробелами.
    while (stream >> rawWord) {
        std::string word = stripPunctuation(rawWord);  // очищаем слово
        // Пустые слова пропускаем.
        if (!word.empty()) {
            words.insert(word);  // добавляем слово в множество
        }
    }
    return words;  // возвращаем множество слов
}

// Функция main — точка входа: находит общие слова двух текстов.
// Возвращает 0.
int main() {
    setupRussianConsole();  // включаем русский вывод

    // Первый текст.
    std::string text1 = "красный синий зелёный кот пёс";
    // Второй текст.
    std::string text2 = "синий зелёный жёлтый кот";

    // Печатаем исходные тексты.
    std::cout << "Текст 1: " << text1 << "\n";
    std::cout << "Текст 2: " << text2 << "\n";

    // Строим множества уникальных слов для обоих текстов.
    std::unordered_set<std::string> set1 = makeWordSet(text1);
    std::unordered_set<std::string> set2 = makeWordSet(text2);

    // Пересечение: слово есть и в первом, и во втором множестве.
    std::unordered_set<std::string> intersection;
    // Перебираем слова первого множества.
    for (const std::string& word : set1) {
        // Если слово есть во втором множестве — добавляем в пересечение.
        if (set2.count(word) > 0) {
            intersection.insert(word);
        }
    }

    // unordered_set не хранит порядок, поэтому для вывода сортируем.
    std::vector<std::string> result(intersection.begin(), intersection.end());
    std::sort(result.begin(), result.end());

    // Печатаем размеры множеств.
    std::cout << "\nУникальных слов в тексте 1: " << set1.size()
              << ", в тексте 2: " << set2.size() << "\n";
    // Печатаем количество и список общих слов.
    std::cout << "Общие слова (" << result.size() << "): ";
    for (const std::string& word : result) {
        std::cout << word << " ";
    }
    std::cout << "\n";
    return 0;  // успешное завершение программы
}
