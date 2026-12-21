// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 5.
// Анализ логов: уникальные IP-адреса и число запросов со статусом 200.
// Строки файла logs.txt имеют вид: [IP] [STATUS]
//
// Сборка: g++ -std=c++17 -o lab9_srs_5 lab9_srs_5.cpp

#include <fstream>
#include <iostream>
#include <map>
#include <set>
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

// Убирает квадратные скобки по краям токена: "[200]" -> "200".
std::string stripBrackets(std::string token) {
    if (!token.empty() && token.front() == '[') {
        token.erase(token.begin());
    }
    if (!token.empty() && token.back() == ']') {
        token.pop_back();
    }
    return token;
}

int main() {
    setupRussianConsole();

    const std::string fileName = "logs.txt";
    std::ifstream input(fileName);
    if (!input.is_open()) {
        std::cout << "Не удалось открыть файл " << fileName << "\n";
        return 1;
    }

    std::set<std::string> uniqueIps;                // множество: без повторов
    std::map<std::string, int> successfulRequests;  // словарь: IP -> счётчик

    std::string line;
    while (std::getline(input, line)) {
        std::istringstream stream(line);
        std::string ipToken, statusToken;
        if (!(stream >> ipToken >> statusToken)) {
            continue;  // пустая или неполная строка
        }
        std::string ip = stripBrackets(ipToken);
        int status = 0;
        try {
            status = std::stoi(stripBrackets(statusToken));
        } catch (const std::exception&) {
            continue;  // статус не число — пропускаем строку
        }

        uniqueIps.insert(ip);
        if (status == 200) {
            successfulRequests[ip]++;  // запрос успешен
        }
    }

    std::cout << "Уникальные IP-адреса (" << uniqueIps.size() << "):\n";
    for (const std::string& ip : uniqueIps) {
        std::cout << "  " << ip << "\n";
    }

    std::cout << "\nУспешные запросы (статус 200) по IP:\n";
    for (const std::string& ip : uniqueIps) {
        int count = 0;
        auto it = successfulRequests.find(ip);
        if (it != successfulRequests.end()) {
            count = it->second;
        }
        std::cout << "  " << ip << ": " << count << "\n";
    }
    return 0;
}
