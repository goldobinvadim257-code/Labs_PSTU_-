#include <iostream>
using namespace std;

const int N = 10;

int sumBelowMain(int a[N][N], int m)
{
    int s = 0;
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (i > j)
                s = s + a[i][j];
        }
    }
    return s;
}

int main()
{
    int n, m;
    int a[N][N];
    int s, maxSum;
    int k;

    cout << "Vvedite kolichestvo matric n = ";
    cin >> n;
    cout << "Vvedite razmer matric m = ";
    cin >> m;

    maxSum = -1000000;
    k = 0;

    for (int t = 0; t < n; t++)
    {
        cout << "Matrica " << t + 1 << ":" << endl;
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < m; j++)
            {
                cin >> a[i][j];
            }
        }

        s = sumBelowMain(a, m);
        cout << "Summa nizhe glavnoy diagonali = " << s << endl;

        if (s > maxSum)
        {
            maxSum = s;
            k = t + 1;
        }
    }

    cout << "Max summa = " << maxSum << endl;
    cout << "Ona u matricy nomer " << k << endl;

    return 0;
}