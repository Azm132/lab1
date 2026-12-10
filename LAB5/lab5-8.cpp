#include <iostream>   // для вывода на экран (cout)
#include <cstdlib>    // для rand() и RAND_MAX
#include <ctime>      // для time(), чтобы менять seed при каждом запуске
using namespace std;  // чтобы не писать std:: перед cout и endl

int main() {
    srand(time(0));   // инициализируем генератор случайных чисел текущим временем

    int N = 10000000;  // сколько всего точек бросаем
    int inside = 0;   // счётчик точек, попавших внутрь круга

    for (int i = 0; i < N; i++) {              // повторяем N раз
        double x = (double)rand() / RAND_MAX;  // случайная координата x от 0 до 1
        double y = (double)rand() / RAND_MAX;  // случайная координата y от 0 до 1

        if (x * x + y * y <= 1) {  // точка внутри круга радиуса 1? (x² + y² <= 1)
            inside++;              // да, засчитываем попадание
        }
    }

    double pi = 4.0 * inside / N;  // доля попаданий ≈ π/4, поэтому умножаем на 4
    cout << "pi = " << pi << endl; // выводим результат
    return 0;                      // программа завершилась успешно
}