#include <iostream>
#include <string>
#include <sstream>

int main() {
    setlocale(LC_ALL, "Russian"); // Для русского языка в консоли

    std::string text = "Привет мир это тестовое предложение для проверки программы";
    std::stringstream ss(text); // Кладем текст в поток
    std::string word;
    
    std::string longest_word = "";
    
    // Пока есть слова в потоке, читаем их по одному
    while (ss >> word) {
        // Если прочитанное слово длиннее сохраненного
        if (word.length() > longest_word.length()) {
            longest_word = word;
        }
    }

    if (longest_word != "") {
        std::cout << "Самое длинное слово: " << longest_word << std::endl;
    } else {
        std::cout << "Текст пуст" << std::endl;
    }

    return 0;
}