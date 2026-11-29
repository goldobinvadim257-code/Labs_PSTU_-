#include <iostream>
using namespace std;

double minVar(char type, int k, ...)
{
    int *p = (int *)&k;
    double m;
    int i;

    if (type == 'i')
    {
        int mi = *(p + 1);
        for (i = 2; i <= k; i++)
        {
            if (*(p + i) < mi)
                mi = *(p + i);
        }
        return (double)mi;
    }
    else
    {
        double *q = (double *)(p + 1);
        m = *q;
        for (i = 1; i < k; i++)
        {
            if (*(q + i) < m)
                m = *(q + i);
        }
        return m;
    }
}

int main()
{
    cout << "min int (5): " << minVar('i', 5, 7, 3, 9, 1, 4) << endl;
    cout << "min int (10): " << minVar('i', 10, 5, 2, 8, 6, 3, 9, 1, 7, 4, 0) << endl;
    cout << "min double (12): " << minVar('d', 12,
        2.5, 1.1, 7.8, 3.3, 0.4, 9.9, 5.5, 6.6, 8.8, 4.4, 2.2, 1.0) << endl;
    return 0;
}