// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 2.
// Общие слова двух текстов (пересечение множеств).
//
// Сборка: g++ -std=c++17 -o lab9_srs_2 lab9_srs_2.cpp

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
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

// Убирает знаки препинания с начала и конца слова.
std::string stripPunctuation(const std::string& word) {
    const std::string punctuation = ".,!?;:()\"'«»—";
    std::size_t begin = 0;
    std::size_t end = word.size();
    while (begin < end && punctuation.find(word[begin]) != std::string::npos) {
        ++begin;
    }
    while (end > begin && punctuation.find(word[end - 1]) != std::string::npos) {
        --end;
    }
    return word.substr(begin, end - begin);
}

// Приводит латинские буквы к нижнему регистру.
std::string toLowerAscii(const std::string& text) {
    std::string result = text;
    for (char& c : result) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return result;
}

// Превращает текст в множество уникальных слов.
std::unordered_set<std::string> makeWordSet(const std::string& text) {
    std::unordered_set<std::string> words;
    std::istringstream stream(toLowerAscii(text));
    std::string rawWord;
    while (stream >> rawWord) {
        std::string word = stripPunctuation(rawWord);
        if (!word.empty()) {
            words.insert(word);
        }
    }
    return words;
}

int main() {
    setupRussianConsole();

    std::string text1 = "красный синий зелёный кот пёс";
    std::string text2 = "синий зелёный жёлтый кот";

    std::cout << "Текст 1: " << text1 << "\n";
    std::cout << "Текст 2: " << text2 << "\n";

    std::unordered_set<std::string> set1 = makeWordSet(text1);
    std::unordered_set<std::string> set2 = makeWordSet(text2);

    // Пересечение: слово есть и в первом, и во втором множестве.
    std::unordered_set<std::string> intersection;
    for (const std::string& word : set1) {
        if (set2.count(word) > 0) {
            intersection.insert(word);
        }
    }

    // unordered_set не хранит порядок, поэтому для вывода сортируем.
    std::vector<std::string> result(intersection.begin(), intersection.end());
    std::sort(result.begin(), result.end());

    std::cout << "\nУникальных слов в тексте 1: " << set1.size()
              << ", в тексте 2: " << set2.size() << "\n";
    std::cout << "Общие слова (" << result.size() << "): ";
    for (const std::string& word : result) {
        std::cout << word << " ";
    }
    std::cout << "\n";
    return 0;
}
