"""Лабораторная работа № 8, задание 5 (мини-группа, вариант 4).

Основная программа: демонстрация модуля lab8_5_array_utils.
Запуск: python lab8_5.py
"""

import lab8_5_array_utils as au


def show(title: str, value) -> None:
    """Красиво печатает строку вида «Название: значение»."""
    print(f"{title:<40} {value}")


def main() -> None:
    """Демонстрирует поиск, сортировку и фильтрацию из модуля."""
    data = [5, 2, 9, 1, 5, 6, 8, 3]
    print("Исходный массив:", data)

    # ----- ПОИСК -----
    print("\n=== Поиск ===")
    show("Линейный поиск числа 9:", au.linear_search(data, 9))           # 2
    show("Линейный поиск числа 5 (первое):", au.linear_search(data, 5))   # 0
    show("Линейный поиск числа 100:", au.linear_search(data, 100))       # -1

    # Для бинарного поиска сначала сортируем массив.
    sorted_data = au.bubble_sort(data)
    show("Отсортированный массив:", sorted_data)
    show("Бинарный поиск числа 6:", au.binary_search(sorted_data, 6))
    show("Бинарный поиск числа 7 (нет в массиве):", au.binary_search(sorted_data, 7))

    # ----- СОРТИРОВКА -----
    print("\n=== Сортировка ===")
    show("По возрастанию:", au.bubble_sort(data))
    show("По убыванию:", au.bubble_sort(data, reverse=True))
    show("Исходный массив не изменился:", data)

    # ----- ФИЛЬТРАЦИЯ -----
    print("\n=== Фильтрация ===")
    show("Чётные:", au.filter_even(data))
    show("Больше 4:", au.filter_greater_than(data, 4))
    # Своё условие через лямбду: числа, кратные 3.
    show("Кратные 3 (лямбда):", au.filter_array(data, lambda x: x % 3 == 0))

    # ----- КРАЕВЫЕ СЛУЧАИ -----
    print("\n=== Краевые случаи ===")
    show("Пустой массив, линейный поиск:", au.linear_search([], 1))
    show("Пустой массив, бинарный поиск:", au.binary_search([], 1))
    show("Пустой массив, сортировка:", au.bubble_sort([]))
    show("Пустой массив, фильтр:", au.filter_even([]))
    show("Один элемент, сортировка:", au.bubble_sort([42]))
    show("Нет подходящих под фильтр:", au.filter_greater_than(data, 100))

    # Обработка исключения: бинарный поиск на неотсортированном массиве.
    try:
        au.binary_search(data, 5)
    except ValueError as error:
        print(f"Ошибка (ожидаемая): {error}")


if __name__ == "__main__":
    main()
