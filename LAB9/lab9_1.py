"""Лабораторная работа № 9, задание 1.

Подсчёт частоты слов в тексте и поиск самого часто встречающегося слова.

Используется словарь (dict): ключ — слово, значение — сколько раз оно
встретилось в тексте.
"""

from collections import Counter


def count_words(text: str) -> dict[str, int]:
    """Подсчитывает частоту каждого слова в тексте.

    Текст приводится к нижнему регистру, знаки препинания отбрасываются.
    Возвращает словарь вида {слово: количество}.
    """
    # Знаки препинания, которые нужно убрать из слов.
    punctuation = ".,!?;:()\"'«»—–"

    frequencies: dict[str, int] = {}  # пустой словарь для подсчёта

    # split() разбивает строку на слова по пробелам и переводам строк.
    for raw_word in text.lower().split():
        # Убираем знаки препинания с обоих концов слова.
        word = raw_word.strip(punctuation)
        if not word:
            continue  # пропускаем пустые слова (например, если было только "—")
        # Если слова ещё нет в словаре, get вернёт 0, и мы запишем 1.
        frequencies[word] = frequencies.get(word, 0) + 1

    return frequencies


def main() -> None:
    """Демонстрирует подсчёт частоты слов и поиск самого частого слова."""
    text = (
        "Python — это круто! Python удобен для анализа данных. "
        "Программирование на Python это интересно."
    )
    print("Текст:", text)

    # Считаем частоту слов.
    frequencies = count_words(text)

    # Выводим словарь частот, отсортированный по убыванию количества.
    print("\nЧастота слов:")
    for word, count in sorted(frequencies.items(), key=lambda item: item[1], reverse=True):
        print(f"  {word:<15} {count}")

    # max() с ключом по значению словаря находит самое частое слово.
    most_common_word = max(frequencies, key=frequencies.get)
    print(f"\nСамое частое слово: «{most_common_word}» "
          f"(частота: {frequencies[most_common_word]})")

    # Дополнительно: collections.Counter — удобный стандартный счётчик.
    counter = Counter(frequencies)
    print("Топ-3 по Counter:", counter.most_common(3))


if __name__ == "__main__":
    main()
