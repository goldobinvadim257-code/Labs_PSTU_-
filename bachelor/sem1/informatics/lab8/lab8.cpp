#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

struct PATIENT
{
    char fio[60];
    char addr[80];
    int card;
    char policy[20];
};

void inputPatient(PATIENT &p)
{
    cout << "FIO: ";
    cin >> p.fio;
    cout << "Adres: ";
    cin >> p.addr;
    cout << "Nomer karty: ";
    cin >> p.card;
    cout << "Nomer polisa: ";
    cin >> p.policy;
}

void printPatient(PATIENT p)
{
    cout << p.fio << " | " << p.addr << " | "
         << p.card << " | " << p.policy << endl;
}

void createFile(const char *name, int n)
{
    FILE *f = fopen(name, "wb");
    if (f == NULL)
    {
        cout << "Oshibka otkrytiya fayla" << endl;
        return;
    }
    PATIENT p;
    for (int i = 0; i < n; i++)
    {
        cout << "Zapis " << i + 1 << ":" << endl;
        inputPatient(p);
        fwrite(&p, sizeof(PATIENT), 1, f);
    }
    fclose(f);
}

void printFile(const char *name)
{
    FILE *f = fopen(name, "rb");
    if (f == NULL)
    {
        cout << "Oshibka otkrytiya fayla" << endl;
        return;
    }
    PATIENT p;
    while (fread(&p, sizeof(PATIENT), 1, f) == 1)
    {
        printPatient(p);
    }
    fclose(f);
}

void deleteByCard(const char *name, int card)
{
    FILE *f = fopen(name, "rb");
    FILE *g = fopen("tmp.dat", "wb");
    if (f == NULL || g == NULL)
    {
        cout << "Oshibka otkrytiya fayla" << endl;
        return;
    }
    PATIENT p;
    int found = 0;
    while (fread(&p, sizeof(PATIENT), 1, f) == 1)
    {
        if (p.card == card)
        {
            found = 1;
        }
        else
        {
            fwrite(&p, sizeof(PATIENT), 1, g);
        }
    }
    fclose(f);
    fclose(g);
    remove(name);
    rename("tmp.dat", name);
    if (found)
        cout << "Zapis udalena" << endl;
    else
        cout << "Zapis ne naydena" << endl;
}

void addToBegin(const char *name)
{
    FILE *f = fopen(name, "rb");
    if (f == NULL)
    {
        cout << "Oshibka otkrytiya fayla" << endl;
        return;
    }
    PATIENT mas[100];
    int n = 0;
    while (fread(&mas[n], sizeof(PATIENT), 1, f) == 1)
    {
        n++;
    }
    fclose(f);

    PATIENT newP[2];
    for (int i = 0; i < 2; i++)
    {
        cout << "Novaya zapis " << i + 1 << ":" << endl;
        inputPatient(newP[i]);
    }

    f = fopen(name, "wb");
    if (f == NULL)
    {
        cout << "Oshibka otkrytiya fayla" << endl;
        return;
    }
    fwrite(newP, sizeof(PATIENT), 2, f);
    fwrite(mas, sizeof(PATIENT), n, f);
    fclose(f);
}

int main()
{
    const char *fname = "patients.dat";
    int n, card;

    cout << "Vvedite kolichestvo pacientov: ";
    cin >> n;
    createFile(fname, n);

    cout << "\nSoderzhimoe fayla:" << endl;
    printFile(fname);

    cout << "\nVvedite nomer karty dlya udaleniya: ";
    cin >> card;
    deleteByCard(fname, card);

    cout << "\nPosle udaleniya:" << endl;
    printFile(fname);

    cout << "\nDobavlenie 2 zapisey v nachalo:" << endl;
    addToBegin(fname);

    cout << "\nItogovoe soderzhimoe:" << endl;
    printFile(fname);

    return 0;
}