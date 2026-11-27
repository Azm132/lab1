def is_perfect(n):
    if n < 2:
        return False
    total = 1  # 1 является делителем любого n > 1
    i = 2
    while i * i <= n:
        if n % i == 0:
            total += i
            if i != n // i:      # чтобы не считать корень дважды
                total += n // i
        i += 1
    return total == n


n = int(input("Введите число: "))
if is_perfect(n):
    print(f"{n} - совершенное число")
else:
    print(f"{n} - не совершенное число")