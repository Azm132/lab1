"""Лабораторная работа № 8, задание 3.

Основная программа, демонстрирующая работу модуля math_utils.

Запуск: python lab8_3.py
(файл lab8_3_math_utils.py должен лежать в той же папке).
"""

# Способ 1: импортировать модуль целиком и обращаться через его имя.
import lab8_3_math_utils as math_utils

# Способ 2: импортировать конкретные функции по именам.
from lab8_3_math_utils import add, divide


def main() -> None:
    """Демонстрация функций модуля math_utils."""
    # Обращение через имя модуля: math_utils.имя_функции(...)
    print("Через имя модуля:")
    print("  multiply(3, 4) =", math_utils.multiply(3, 4))
    print("  subtract(10, 3) =", math_utils.subtract(10, 3))
    print("  power(2, 10) =", math_utils.power(2, 10))
    print("  square_root(49) =", math_utils.square_root(49))
    print("  PI =", math_utils.PI)
    print("  E =", math_utils.E)

    # Обращение к напрямую импортированным функциям.
    print("\nЧерез импортированные имена:")
    print("  add(3, 5) =", add(3, 5))
    print("  divide(10, 2) =", divide(10, 2))

    # Обработка исключений: деление на ноль и корень из отрицательного числа.
    print("\nОбработка исключений:")
    try:
        divide(10, 0)
    except ValueError as error:
        print(f"  Ошибка (ожидаемая): {error}")

    try:
        math_utils.square_root(-4)
    except ValueError as error:
        print(f"  Ошибка (ожидаемая): {error}")


if __name__ == "__main__":
    main()
