"""Лабораторная работа № 10, задание 3 (мини-группа, вариант 4).

Парсер URL.

Задача: дан файл с URL-адресами. Нужно выделить уникальные домены
и подсчитать их количество.

Запуск:
    python lab10_3.py                 # читает lab10_urls.txt рядом со скриптом
    python lab10_3.py путь_к_файлу    # читает указанный файл
"""

import sys                     # sys.argv — аргументы командной строки
from pathlib import Path       # Path — удобная работа с путями к файлам
from urllib.parse import urlparse  # urlparse — стандартный разбор URL


# Функция extract_domain — извлекает домен (host) из URL.
# Возвращает строку с доменом или None, если URL некорректен.
def extract_domain(url: str) -> str | None:
    """Извлекает домен (host) из URL. Возвращает None, если URL некорректен."""
    url = url.strip()  # убираем пробелы и переводы строк по краям
    # Пустая строка не может быть URL — сразу возвращаем None.
    if not url:
        return None

    # urlparse корректно разбирает URL, даже если схема не указана — тогда
    # передаём её явно, чтобы hostname определился.
    prepared = url if "://" in url else "http://" + url
    # Разбираем URL на части: схема, хост, путь, параметры и т. д.
    parsed = urlparse(prepared)

    # hostname возвращает домен без порта и в нижнем регистре.
    host = parsed.hostname
    # Если хост не определился — URL некорректен.
    if not host:
        return None
    # Простейшая проверка: у настоящего домена должна быть точка
    # (localhost и IP-адреса в этой задаче не считаем доменами).
    if "." not in host:
        return None
    return host  # возвращаем найденный домен


# Функция main — точка входа: читает файл с URL, считает уникальные
# домены и их частоту, выводит результат и число пропущенных строк.
def main() -> None:
    """Читает файл с URL, считает уникальные домены и их частоту."""
    # Если пользователь передал путь аргументом — берём его.
    if len(sys.argv) > 1:
        file_path = Path(sys.argv[1])
    else:
        # Иначе ищем lab10_urls.txt в папке, где лежит этот скрипт.
        file_path = Path(__file__).resolve().parent / "lab10_urls.txt"

    # Печатаем путь к обрабатываемому файлу.
    print(f"Файл: {file_path}\n")

    # Пытаемся открыть файл и прочитать все строки.
    try:
        # with сам закрывает файл после выхода из блока.
        # encoding="utf-8" нужен для корректного чтения текста.
        with open(file_path, "r", encoding="utf-8") as file:
            urls = file.readlines()  # список строк файла
    # Файл не найден — сообщаем и выходим.
    except FileNotFoundError:
        print("Ошибка: файл не найден!")
        return
    # Нет прав на чтение — сообщаем и выходим.
    except PermissionError:
        print("Ошибка: нет прав на чтение файла!")
        return

    # Словарь: домен -> сколько раз он встретился.
    domain_counts: dict[str, int] = {}
    skipped = 0  # количество некорректных строк

    # Перебираем строки файла; enumerate даёт номер строки с единицы.
    for line_number, raw_url in enumerate(urls, start=1):
        url = raw_url.strip()  # убираем пробелы и перевод строки
        # Пустые строки пропускаем.
        if not url:
            continue  # переходим к следующей строке

        # Пытаемся выделить домен из URL.
        domain = extract_domain(url)
        # Если домен не выделен — строка некорректна.
        if domain is None:
            print(f"Предупреждение: строка {line_number} ({url!r}) — некорректный URL, пропущена")
            skipped += 1  # увеличиваем счётчик пропущенных строк
            continue      # переходим к следующей строке

        # Увеличиваем счётчик для домена (get вернёт 0, если домена ещё нет).
        domain_counts[domain] = domain_counts.get(domain, 0) + 1

    # Уникальные домены — это ключи словаря; сортируем их для красивого вывода.
    unique_domains = sorted(domain_counts)

    # Печатаем каждый уникальный домен с частотой.
    print("\nУникальные домены:")
    for domain in unique_domains:
        print(f"  {domain:<25} частота: {domain_counts[domain]}")

    # Итог: число уникальных доменов и пропущенных строк.
    print(f"\nКоличество уникальных доменов: {len(unique_domains)}")
    print(f"Пропущено некорректных строк: {skipped}")


# Этот блок выполняется только при прямом запуске файла.
if __name__ == "__main__":
    main()  # вызываем главную функцию
