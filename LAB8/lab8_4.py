"""Лабораторная работа № 8, задание 4.

Рекурсивные алгоритмы:
  1) сумма цифр числа;
  2) переворот строки;
  3) проверка строки на палиндром;
  4) бинарный поиск в отсортированном массиве.

В каждой функции есть базовый случай (когда рекурсия останавливается)
и рекурсивный шаг (вызов функции с меньшей задачей).
"""


def sum_digits(n: int) -> int:
    """Возвращает сумму цифр неотрицательного целого числа n рекурсивно."""
    n = abs(n)  # работаем с модулем числа, чтобы поддержать отрицательные
    # Базовый случай: одна цифра — её сумма и есть само число.
    if n < 10:
        return n
    # Рекурсивный шаг: последняя цифра (n % 10) + сумма цифр остатка (n // 10).
    return n % 10 + sum_digits(n // 10)


def reverse_string(text: str) -> str:
    """Возвращает строку text, записанную в обратном порядке."""
    # Базовый случай: пустая строка или строка из одного символа
    # переворачиваются сами в себя.
    if len(text) <= 1:
        return text
    # Рекурсивный шаг: переворачиваем строку без первого символа
    # и дописываем первый символ в конец.
    return reverse_string(text[1:]) + text[0]


def is_palindrome(text: str) -> bool:
    """Проверяет, является ли строка палиндромом (без учёта регистра и пробелов)."""
    # Подготовка: приводим к нижнему регистру и убираем пробелы.
    cleaned = "".join(ch.lower() for ch in text if ch != " ")
    return _is_palindrome_recursive(cleaned)


def _is_palindrome_recursive(text: str) -> bool:
    """Вспомогательная рекурсивная проверка палиндрома."""
    # Базовый случай: строка из 0 или 1 символа — всегда палиндром.
    if len(text) <= 1:
        return True
    # Если крайние символы не совпадают — это не палиндром.
    if text[0] != text[-1]:
        return False
    # Рекурсивный шаг: проверяем строку без крайних символов.
    return _is_palindrome_recursive(text[1:-1])


def binary_search(arr: list[int], target: int, low: int, high: int) -> int:
    """Рекурсивный бинарный поиск в отсортированном по возрастанию массиве.

    Возвращает индекс элемента target или -1, если элемента нет.
    """
    # Базовый случай: границы поиска пересеклись — элемента в массиве нет.
    if low > high:
        return -1

    # Середина текущего отрезка.
    mid = (low + high) // 2

    if arr[mid] == target:
        return mid  # нашли элемент — возвращаем его индекс
    if arr[mid] < target:
        # Искомое число больше середины, значит оно справа от mid.
        return binary_search(arr, target, mid + 1, high)
    # Искомое число меньше середины, значит оно слева от mid.
    return binary_search(arr, target, low, mid - 1)


def main() -> None:
    """Демонстрация всех четырёх рекурсивных функций."""
    print("1) Сумма цифр числа:")
    for number in [0, 7, 12345, 9999, 100500]:
        print(f"   sum_digits({number}) = {sum_digits(number)}")

    print("\n2) Переворот строки:")
    for text in ["Python", "hello", "abcde", "я"]:
        print(f"   reverse_string({text!r}) = {reverse_string(text)!r}")

    print("\n3) Проверка на палиндром:")
    for text in ["racecar", "level", "А роза упала на лапу Азора", "Python", "шалаш"]:
        result = "да" if is_palindrome(text) else "нет"
        print(f"   {text!r} — палиндром? {result}")

    print("\n4) Бинарный поиск:")
    sorted_array = [1, 3, 5, 7, 9, 11, 13, 15]
    print(f"   Массив: {sorted_array}")
    for target in [1, 7, 15, 4, 20]:
        index = binary_search(sorted_array, target, 0, len(sorted_array) - 1)
        message = f"индекс {index}" if index != -1 else "не найден"
        print(f"   Поиск {target}: {message}")


if __name__ == "__main__":
    main()
