#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    int n, m, k, i, j;
    int **a;
    int **b;

    cout << "Vvedite kolichestvo strok: ";
    cin >> n;
    cout << "Vvedite kolichestvo stolbcov: ";
    cin >> m;
    cout << "Vvedite nomer stolbca dlya dobavleniya (1.." << m + 1 << "): ";
    cin >> k;

    srand(time(0));

    a = new int*[n];
    for (i = 0; i < n; i++) {
        a[i] = new int[m];
    }

    cout << "Ishodnyi massiv:" << endl;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            a[i][j] = rand() % 20;
            cout << a[i][j] << " ";
        }
        cout << endl;
    }

    b = new int*[n];
    for (i = 0; i < n; i++) {
        b[i] = new int[m + 1];
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < m + 1; j++) {
            if (j < k - 1) {
                b[i][j] = a[i][j];
            } else if (j == k - 1) {
                b[i][j] = rand() % 20;
            } else {
                b[i][j] = a[i][j - 1];
            }
        }
    }

    cout << "Massiv posle dobavleniya stolbca nomer " << k << ":" << endl;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m + 1; j++) {
            cout << b[i][j] << " ";
        }
        cout << endl;
    }

    for (i = 0; i < n; i++) {
        delete[] a[i];
        delete[] b[i];
    }
    delete[] a;
    delete[] b;

    return 0;
}