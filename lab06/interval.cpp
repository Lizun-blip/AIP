#include <iostream>
#include <memory>
using namespace std;

int main()
{

    int n, c, d;
    int* p;
    int count = 0;

    cout << "Введите размер массива n: ";
    if (!(cin >> n) || n <= 0) return 1;

    auto a = make_unique<int[]>(n);

    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < n; i++)
        if (!(cin >> a[i])) return 1;

    cout << "Введите границы отрезка c и d (c < d): ";
    if (!(cin >> c >> d)) return 1;

    if (c >= d)
    {
        cout << "Ошибка: должно быть c < d" << endl;

        return 1;
    }
    p = a.get();
    for (int i = 0; i < n; i++)
    {
        if (*p >= c && *p <= d)
            count++;
        p++;
    }
    cout << "Количество элементов в отрезке [" << c << ", " << d << "]: " << count << endl;



    return 0;
}
