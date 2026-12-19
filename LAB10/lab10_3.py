"""Лабораторная работа № 10, задание 3 (мини-группа, вариант 4).

Парсер URL.

Задача: дан файл с URL-адресами. Нужно выделить уникальные домены
и подсчитать их количество.

Запуск:
    python lab10_3.py                 # читает lab10_urls.txt рядом со скриптом
    python lab10_3.py путь_к_файлу    # читает указанный файл
"""

import sys
from pathlib import Path
from urllib.parse import urlparse


def extract_domain(url: str) -> str | None:
    """Извлекает домен (host) из URL. Возвращает None, если URL некорректен."""
    url = url.strip()
    if not url:
        return None

    # urlparse корректно разбирает URL, даже если схема не указана — тогда
    # передаём её явно, чтобы hostname определился.
    prepared = url if "://" in url else "http://" + url
    parsed = urlparse(prepared)

    # hostname возвращает домен без порта и в нижнем регистре.
    host = parsed.hostname
    if not host:
        return None
    # Простейшая проверка: у настоящего домена должна быть точка
    # (localhost и IP-адреса в этой задаче не считаем доменами).
    if "." not in host:
        return None
    return host


def main() -> None:
    """Читает файл с URL, считает уникальные домены и их частоту."""
    if len(sys.argv) > 1:
        file_path = Path(sys.argv[1])
    else:
        file_path = Path(__file__).resolve().parent / "lab10_urls.txt"

    print(f"Файл: {file_path}\n")

    try:
        with open(file_path, "r", encoding="utf-8") as file:
            urls = file.readlines()
    except FileNotFoundError:
        print("Ошибка: файл не найден!")
        return
    except PermissionError:
        print("Ошибка: нет прав на чтение файла!")
        return

    # Словарь: домен -> сколько раз он встретился.
    domain_counts: dict[str, int] = {}
    skipped = 0  # количество некорректных строк

    for line_number, raw_url in enumerate(urls, start=1):
        url = raw_url.strip()
        if not url:
            continue  # пустые строки пропускаем

        domain = extract_domain(url)
        if domain is None:
            print(f"Предупреждение: строка {line_number} ({url!r}) — некорректный URL, пропущена")
            skipped += 1
            continue

        # Увеличиваем счётчик для домена (get вернёт 0, если домена ещё нет).
        domain_counts[domain] = domain_counts.get(domain, 0) + 1

    # Уникальные домены — это ключи словаря; сортируем их для красивого вывода.
    unique_domains = sorted(domain_counts)

    print("\nУникальные домены:")
    for domain in unique_domains:
        print(f"  {domain:<25} частота: {domain_counts[domain]}")

    print(f"\nКоличество уникальных доменов: {len(unique_domains)}")
    print(f"Пропущено некорректных строк: {skipped}")


if __name__ == "__main__":
    main()
