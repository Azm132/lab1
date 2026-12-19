"""Лабораторная работа № 10, задание 1.

Чтение файла и фильтрация строк.

Задача: прочитать текстовый файл и вывести только те строки,
которые содержат слово "ERROR".

Запуск:
    python lab10_1.py                 # читает lab10_app.log рядом со скриптом
    python lab10_1.py путь_к_файлу    # читает указанный файл
"""

import sys
from pathlib import Path


def print_error_lines(file_path: Path) -> int:
    """Выводит строки файла, содержащие ERROR. Возвращает их количество."""
    count = 0
    # Контекстный менеджер with автоматически закрывает файл,
    # даже если во время чтения произошла ошибка.
    # encoding="utf-8" нужен для корректного чтения русского текста.
    with open(file_path, "r", encoding="utf-8") as file:
        # Читаем файл построчно — это эффективно даже для больших файлов.
        for line_number, line in enumerate(file, start=1):
            if "ERROR" in line:
                # rstrip() убирает символ перевода строки в конце.
                # Номер строки помогает ориентироваться в большом логе.
                print(f"{line_number:>3}: {line.rstrip()}")
                count += 1
    return count


def main() -> None:
    """Определяет путь к файлу и обрабатывает ошибки чтения."""
    # Если пользователь передал путь аргументом командной строки — берём его.
    # Иначе ищем lab10_app.log в папке, где лежит этот скрипт.
    if len(sys.argv) > 1:
        file_path = Path(sys.argv[1])
    else:
        file_path = Path(__file__).resolve().parent / "lab10_app.log"

    print(f"Файл: {file_path}\n")

    # Обрабатываем типичные ошибки работы с файлами.
    try:
        found = print_error_lines(file_path)
    except FileNotFoundError:
        print("Ошибка: файл не найден!")
        return
    except PermissionError:
        print("Ошибка: нет прав на чтение файла!")
        return
    except UnicodeDecodeError:
        print("Ошибка: не удалось прочитать файл в кодировке UTF-8!")
        return

    if found == 0:
        print("Строк со словом ERROR не найдено.")
    else:
        print(f"\nНайдено строк с ERROR: {found}")


if __name__ == "__main__":
    main()
