"""Лабораторная работа № 10, задание 2.

Статистика по файлу с числами.

Задача: прочитать файл с числами (по одному числу на строку) и вычислить
их сумму, среднее арифметическое и максимум.

Запуск:
    python lab10_2.py                   # читает lab10_numbers.txt рядом со скриптом
    python lab10_2.py путь_к_файлу      # читает указанный файл
"""

import sys
from pathlib import Path


def calculate_stats(file_path: Path) -> tuple[int, float, float, float] | None:
    """Читает числа из файла и возвращает (количество, сумма, среднее, максимум).

    Некорректные строки пропускаются с предупреждением.
    Если подходящих чисел нет, возвращает None.
    """
    numbers: list[float] = []

    with open(file_path, "r", encoding="utf-8") as file:
        for line_number, raw_line in enumerate(file, start=1):
            line = raw_line.strip()  # убираем пробелы и перевод строки
            if not line:
                continue  # пустые строки пропускаем

            try:
                # float() преобразует строку в число; если строка не число,
                # возникнет исключение ValueError.
                numbers.append(float(line))
            except ValueError:
                print(f"Предупреждение: строка {line_number} ({line!r}) — не число, пропущена")

    # Если чисел не оказалось, статистику посчитать нельзя.
    if not numbers:
        return None

    count = len(numbers)
    total = sum(numbers)          # сумма всех чисел
    average = total / count       # среднее арифметическое
    maximum = max(numbers)        # максимальное число
    return count, total, average, maximum


def main() -> None:
    """Определяет путь к файлу, вызывает подсчёт и выводит результат."""
    if len(sys.argv) > 1:
        file_path = Path(sys.argv[1])
    else:
        file_path = Path(__file__).resolve().parent / "lab10_numbers.txt"

    print(f"Файл: {file_path}\n")

    try:
        stats = calculate_stats(file_path)
    except FileNotFoundError:
        print("Ошибка: файл не найден!")
        return
    except PermissionError:
        print("Ошибка: нет прав на чтение файла!")
        return

    if stats is None:
        print("В файле нет чисел для анализа.")
        return

    count, total, average, maximum = stats
    print(f"Количество чисел: {count}")
    print(f"Сумма:            {total:g}")
    print(f"Среднее:          {average:g}")
    print(f"Максимум:         {maximum:g}")


if __name__ == "__main__":
    main()
