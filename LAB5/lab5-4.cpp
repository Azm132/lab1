#include <iostream>
#include <vector>
#include <windows.h>
using namespace std;

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int n;
    cout << "Введите число: ";
    cin >> n;

    int original = n;
    vector<int> factors;

    for (int divisor = 2; divisor * divisor <= n; ++divisor)
    {
        while (n%divisor==0)
        {
            factors.push_back(divisor);
            n /= divisor;
        }
    }

    if (n>1)
    {
        factors.push_back(n);
    }

    cout << original << " = ";
    for (size_t i = 0; i < factors.size(); ++i)
    {
        if (i>0) cout << " x ";
        cout << factors[i];
    }
    cout << endl;

    return 0;
}