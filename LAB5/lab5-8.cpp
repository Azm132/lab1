#include <iostream>
using namespace std;

bool isPerfect(long long n) {
    if (n < 2) return false;
    long long sum = 1;  // 1 является делителем любого n > 1
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i)  // чтобы не считать корень дважды
                sum += n / i;
        }
    }
    return sum == n;
}

int main() {
    long long n;
    cout << "Введите число: ";
    cin >> n;
    if (isPerfect(n))
        cout << n << " - совершенное число" << endl;
    else
        cout << n << " - не совершенное число" << endl;
    return 0;
}