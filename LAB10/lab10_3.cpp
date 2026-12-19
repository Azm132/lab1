// Лабораторная работа № 10, задание 3 (мини-группа, вариант 4).
// Парсер URL.
//
// Задача: дан файл с URL-адресами. Нужно выделить уникальные домены
// и подсчитать их количество.
//
// Сборка (из папки LAB10):
//   g++ -std=c++17 -o lab10_3 lab10_3.cpp
// Запуск:
//   ./lab10_3                  (читает lab10_urls.txt из текущей папки)
//   ./lab10_3 путь_к_файлу     (читает указанный файл)

#include <fstream>
#include <iostream>
#include <map>
#include <set>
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

// Убирает пробелы, табуляцию и '\r' с начала и конца строки.
std::string trim(const std::string& text) {
    const std::string spaces = " \t\r\n";
    size_t begin = 0;
    size_t end = text.size();

    while (begin < end && spaces.find(text[begin]) != std::string::npos) {
        ++begin;
    }
    while (end > begin && spaces.find(text[end - 1]) != std::string::npos) {
        --end;
    }
    return text.substr(begin, end - begin);
}

// Извлекает домен из URL. Возвращает пустую строку, если URL некорректен.
std::string extractDomain(const std::string& rawUrl) {
    std::string url = trim(rawUrl);
    if (url.empty()) {
        return "";
    }

    // Ищем схему "://". Если её нет, считаем, что URL начинается с домена.
    size_t schemePos = url.find("://");
    size_t hostStart = (schemePos == std::string::npos) ? 0 : schemePos + 3;

    // Домен заканчивается на '/', '?' или '#' (начало пути/параметров/якоря).
    size_t hostEnd = url.find_first_of("/?#", hostStart);
    std::string host;
    if (hostEnd == std::string::npos) {
        host = url.substr(hostStart);
    } else {
        host = url.substr(hostStart, hostEnd - hostStart);
    }

    // Если в URL указан логин:пароль@домен — берём часть после '@'.
    size_t atPos = host.find('@');
    if (atPos != std::string::npos) {
        host = host.substr(atPos + 1);
    }

    // Отбрасываем порт (часть после ':').
    size_t colonPos = host.find(':');
    if (colonPos != std::string::npos) {
        host = host.substr(0, colonPos);
    }

    // Приводим латинские буквы к нижнему регистру (домены регистронезависимы).
    for (char& c : host) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }

    // Простейшая проверка: домен должен содержать точку и не содержать пробелов.
    if (host.empty() || host.find('.') == std::string::npos ||
        host.find(' ') != std::string::npos) {
        return "";
    }
    return host;
}

int main(int argc, char* argv[]) {
    setupRussianConsole();

    std::string filePath = (argc > 1) ? argv[1] : "lab10_urls.txt";
    std::cout << "Файл: " << filePath << "\n\n";

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл (не найден или нет прав)!\n";
        return 1;
    }

    // std::set автоматически хранит только уникальные домены и сортирует их.
    std::set<std::string> uniqueDomains;
    // std::map хранит частоту каждого домена.
    std::map<std::string, int> domainCounts;
    int skipped = 0;  // количество некорректных строк

    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        std::string url = trim(line);
        if (url.empty()) {
            continue;  // пустые строки пропускаем
        }

        std::string domain = extractDomain(url);
        if (domain.empty()) {
            std::cout << "Предупреждение: строка " << lineNumber
                      << " (\"" << url << "\") — некорректный URL, пропущена\n";
            ++skipped;
            continue;
        }

        uniqueDomains.insert(domain);  // дубликаты игнорируются
        domainCounts[domain]++;        // увеличиваем счётчик домена
    }
    file.close();

    std::cout << "\nУникальные домены:\n";
    for (const std::string& domain : uniqueDomains) {
        std::cout << "  " << domain << " — частота: "
                  << domainCounts[domain] << "\n";
    }

    std::cout << "\nКоличество уникальных доменов: " << uniqueDomains.size() << "\n";
    std::cout << "Пропущено некорректных строк: " << skipped << "\n";
    return 0;
}
