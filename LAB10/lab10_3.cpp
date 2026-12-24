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

#include <fstream>   // std::ifstream — чтение файла
#include <iostream>  // std::cout, std::cerr — вывод в консоль
#include <map>       // std::map — словарь «домен -> частота»
#include <set>       // std::set — множество уникальных доменов
#include <string>    // std::string — строки

#ifdef _WIN32
#include <windows.h>  // для настройки кодировки консоли Windows
#endif

// Функция setupRussianConsole — включает UTF-8 в консоли Windows,
// чтобы русские сообщения выводились корректно. Ничего не возвращает.
void setupRussianConsole() {
#ifdef _WIN32
    SetConsoleCP(65001);        // кодировка ввода — UTF-8
    SetConsoleOutputCP(65001);  // кодировка вывода — UTF-8
#endif
}

// Функция trim — убирает пробелы, табуляцию и '\r' с начала и конца строки.
// Возвращает новую строку без лишних пробельных символов по краям.
std::string trim(const std::string& text) {
    const std::string spaces = " \t\r\n";  // символы, которые считаем пробельными
    size_t begin = 0;                      // индекс первого полезного символа
    size_t end = text.size();              // индекс после последнего полезного

    // Двигаем начало вправо, пока там пробельный символ.
    while (begin < end && spaces.find(text[begin]) != std::string::npos) {
        ++begin;
    }
    // Двигаем конец влево, пока там пробельный символ.
    while (end > begin && spaces.find(text[end - 1]) != std::string::npos) {
        --end;
    }
    // Возвращаем вырезанную часть строки.
    return text.substr(begin, end - begin);
}

// Функция extractDomain — извлекает домен (host) из URL.
// Возвращает пустую строку, если URL некорректен или домен не найден.
std::string extractDomain(const std::string& rawUrl) {
    std::string url = trim(rawUrl);  // убираем пробелы по краям
    // Пустая строка не может быть URL.
    if (url.empty()) {
        return "";  // возвращаем пустую строку как признак ошибки
    }

    // Ищем схему "://". Если её нет, считаем, что URL начинается с домена.
    size_t schemePos = url.find("://");
    // После схемы домен начинается с позиции schemePos + 3, иначе с нуля.
    size_t hostStart = (schemePos == std::string::npos) ? 0 : schemePos + 3;

    // Домен заканчивается на '/', '?' или '#' (начало пути/параметров/якоря).
    size_t hostEnd = url.find_first_of("/?#", hostStart);
    std::string host;  // сюда запишем найденный домен
    // Если разделитель не найден — домен тянется до конца строки.
    if (hostEnd == std::string::npos) {
        host = url.substr(hostStart);
    } else {
        // Иначе домен — часть строки от hostStart до hostEnd.
        host = url.substr(hostStart, hostEnd - hostStart);
    }

    // Если в URL указан логин:пароль@домен — берём часть после '@'.
    size_t atPos = host.find('@');
    if (atPos != std::string::npos) {
        host = host.substr(atPos + 1);  // отбрасываем логин и пароль
    }

    // Отбрасываем порт (часть после ':').
    size_t colonPos = host.find(':');
    if (colonPos != std::string::npos) {
        host = host.substr(0, colonPos);  // оставляем только домен без порта
    }

    // Приводим латинские буквы к нижнему регистру (домены регистронезависимы).
    for (char& c : host) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');  // переводим букву в нижний регистр
        }
    }

    // Простейшая проверка: домен должен содержать точку и не содержать пробелов.
    if (host.empty() || host.find('.') == std::string::npos ||
        host.find(' ') != std::string::npos) {
        return "";  // некорректный домен
    }
    return host;  // возвращаем нормализованный домен
}

// Функция main — точка входа: читает файл с URL, выделяет домены,
// считает уникальные домены и частоту каждого из них.
// Возвращает 0 при успехе и 1, если файл не открылся.
int main(int argc, char* argv[]) {
    setupRussianConsole();  // настраиваем русский вывод

    // Берём путь из аргумента командной строки или файл по умолчанию.
    std::string filePath = (argc > 1) ? argv[1] : "lab10_urls.txt";
    // Показываем, какой файл обрабатывается.
    std::cout << "Файл: " << filePath << "\n\n";

    // Открываем файл для чтения.
    std::ifstream file(filePath);
    // Проверяем, что файл успешно открылся.
    if (!file.is_open()) {
        // Если открыть не удалось — выводим ошибку и завершаемся с кодом 1.
        std::cerr << "Ошибка: не удалось открыть файл (не найден или нет прав)!\n";
        return 1;
    }

    // std::set автоматически хранит только уникальные домены и сортирует их.
    std::set<std::string> uniqueDomains;
    // std::map хранит частоту каждого домена.
    std::map<std::string, int> domainCounts;
    int skipped = 0;  // количество некорректных строк

    std::string line;   // очередная строка файла
    int lineNumber = 0; // номер строки для сообщений
    // Читаем файл построчно до конца.
    while (std::getline(file, line)) {
        ++lineNumber;               // увеличиваем номер строки
        std::string url = trim(line);  // убираем пробелы по краям
        // Пустые строки пропускаем.
        if (url.empty()) {
            continue;
        }

        // Пытаемся выделить домен из строки.
        std::string domain = extractDomain(url);
        // Пустая строка означает, что URL некорректен.
        if (domain.empty()) {
            std::cout << "Предупреждение: строка " << lineNumber
                      << " (\"" << url << "\") — некорректный URL, пропущена\n";
            ++skipped;   // учитываем пропущенную строку
            continue;    // переходим к следующей строке
        }

        uniqueDomains.insert(domain);  // дубликаты игнорируются множеством
        domainCounts[domain]++;        // увеличиваем счётчик домена (и создаём его)
    }
    file.close();  // закрываем файл после чтения

    // Выводим список уникальных доменов и частоту каждого.
    std::cout << "\nУникальные домены:\n";
    for (const std::string& domain : uniqueDomains) {
        std::cout << "  " << domain << " — частота: "
                  << domainCounts[domain] << "\n";
    }

    // Итоговые показатели: число уникальных доменов и пропущенных строк.
    std::cout << "\nКоличество уникальных доменов: " << uniqueDomains.size() << "\n";
    std::cout << "Пропущено некорректных строк: " << skipped << "\n";
    return 0;  // успешное завершение
}
