#include <iostream>
using namespace std;

double addFrac(double a, double b)
{
    return a + b;
}

void addFrac(int a, int b, int c, int d, int &num, int &den)
{
    num = a * d + c * b;
    den = b * d;
}

int main()
{
    double x, y;
    int a, b, c, d;
    int num, den;

    cout << "Vvedite dve desyatichnye drobi: ";
    cin >> x >> y;
    cout << "Summa desyatichnyh = " << addFrac(x, y) << endl;

    cout << "Vvedite a/b i c/d: ";
    cin >> a >> b >> c >> d;
    addFrac(a, b, c, d, num, den);
    cout << "Summa obyknovennyh = " << num << "/" << den << endl;

    return 0;
}