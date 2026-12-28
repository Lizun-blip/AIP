#include <iostream>
#include <iomanip>
#include <memory>
using namespace std;

int main()
{

    double tmp;
    int i, j, n, m, imax = -1, jmax = -1, imin = -1, jmin = -1;

    cout << "Введите размер: n, m" << endl;
    if (!(cin >> n >> m) || n <= 0 || m <= 0) return 1;

    auto a = make_unique<unique_ptr<double[]>[]>(n);
    for (i = 0; i < n; i++)
        a[i] = make_unique<double[]>(m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
        {
            cout << "Введите a[" << i << "][" << j << "]: ";
            if (!(cin >> a[i][j])) return 1;
        }

    cout << "Массив A:" << endl;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
            cout << setw(9) << a[i][j] << " ";
        cout << endl;
    }
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
        {
            if (a[i][j] < 0)
            {
                if (imax == -1 || a[i][j] > a[imax][jmax])
                {
                    imax = i;
                    jmax = j;
                }
            }
            if (a[i][j] > 0)
            {
                if (imin == -1 || a[i][j] < a[imin][jmin])
                {
                    imin = i;
                    jmin = j;
                }
            }
        }

    if (imax == -1 || imin == -1)
    {
        cout << "Нет нужных элементов" << endl;
    }
    else
    {
        tmp = a[imin][jmin];
        a[imin][jmin] = a[imax][jmax];
        a[imax][jmax] = tmp;

        cout << "Результат:" << endl;
        for (i = 0; i < n; i++)
        {
            for (j = 0; j < m; j++)
                cout << setw(9) << a[i][j] << " ";
            cout << endl;
        }
    }



    return 0;
}
