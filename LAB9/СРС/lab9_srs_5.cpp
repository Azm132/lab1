// Лабораторная работа № 9. Самостоятельная работа (СРС), задание 5.
// Анализ логов: уникальные IP-адреса и число запросов со статусом 200.
// Строки файла logs.txt имеют вид: [IP] [STATUS]
//
// Сборка: g++ -std=c++17 -o lab9_srs_5 lab9_srs_5.cpp

#include <fstream>   // std::ifstream — чтение файла
#include <iostream>  // std::cout — вывод в консоль
#include <map>       // std::map — словарь «IP -> счётчик»
#include <set>       // std::set — множество уникальных IP
#include <sstream>   // std::istringstream — разбор строки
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

// Функция stripBrackets — убирает квадратные скобки по краям токена:
// "[200]" превращается в "200". Возвращает очищенную строку.
std::string stripBrackets(std::string token) {
    // Если первый символ — '[', удаляем его.
    if (!token.empty() && token.front() == '[') {
        token.erase(token.begin());
    }
    // Если последний символ — ']', удаляем его.
    if (!token.empty() && token.back() == ']') {
        token.pop_back();
    }
    return token;  // возвращаем токен без скобок
}

// Функция main — точка входа: читает logs.txt, собирает уникальные IP
// и считает запросы со статусом 200 по каждому IP. Возвращает 0 или 1.
int main() {
    setupRussianConsole();  // включаем русский вывод

    const std::string fileName = "logs.txt";  // имя файла с логами
    std::ifstream input(fileName);            // открываем файл для чтения
    // Проверяем, что файл успешно открылся.
    if (!input.is_open()) {
        std::cout << "Не удалось открыть файл " << fileName << "\n";
        return 1;  // ненулевой код означает ошибку
    }

    std::set<std::string> uniqueIps;                // множество: без повторов
    std::map<std::string, int> successfulRequests;  // словарь: IP -> счётчик

    std::string line;  // очередная строка файла
    // Читаем файл построчно до конца.
    while (std::getline(input, line)) {
        std::istringstream stream(line);  // поток для разбора строки
        std::string ipToken, statusToken; // токены IP и статуса
        // Читаем два токена; если не получилось — строка пустая или неполная.
        if (!(stream >> ipToken >> statusToken)) {
            continue;  // пустая или неполная строка
        }
        std::string ip = stripBrackets(ipToken);  // убираем скобки у IP
        int status = 0;                           // числовой код статуса
        try {
            // Пытаемся превратить статус в число.
            status = std::stoi(stripBrackets(statusToken));
        } catch (const std::exception&) {
            continue;  // статус не число — пропускаем строку
        }

        uniqueIps.insert(ip);  // запоминаем IP в множестве уникальных
        // Учитываем только успешные запросы (статус 200).
        if (status == 200) {
            successfulRequests[ip]++;  // запрос успешен
        }
    }

    // Печатаем все уникальные IP-адреса.
    std::cout << "Уникальные IP-адреса (" << uniqueIps.size() << "):\n";
    for (const std::string& ip : uniqueIps) {
        std::cout << "  " << ip << "\n";
    }

    // Печатаем число успешных запросов по каждому IP.
    std::cout << "\nУспешные запросы (статус 200) по IP:\n";
    for (const std::string& ip : uniqueIps) {
        int count = 0;  // счётчик успешных запросов для этого IP
        auto it = successfulRequests.find(ip);  // ищем IP в словаре
        // Если IP есть в словаре — берём его счётчик.
        if (it != successfulRequests.end()) {
            count = it->second;
        }
        std::cout << "  " << ip << ": " << count << "\n";
    }
    return 0;  // успешное завершение программы
}
