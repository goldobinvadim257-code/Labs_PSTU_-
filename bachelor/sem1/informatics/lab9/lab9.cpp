#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

int main() {
    const int MAXLINE = 255;
    FILE *f1, *f2;
    char buf[MAXLINE];
    char longest[MAXLINE] = "";
    int lenLongest = 0;
    int i, start, len, words;
    bool inWord;

    f1 = fopen("F1.txt", "w");
    if (f1 == NULL) {
        cout << "Oshibka otkrytiya F1" << endl;
        return 1;
    }

    fputs("Privet\n", f1);
    fputs("Eto testovaya stroka\n", f1);
    fputs("Programmirovanie\n", f1);
    fputs("C++ yazyk\n", f1);
    fputs("Fail\n", f1);
    fputs("Strokovyi vvod vyvod\n", f1);
    fputs("Algoritm\n", f1);
    fputs("Laboratornaya rabota nomer devyat\n", f1);
    fputs("Massiv\n", f1);
    fputs("Zavershenie raboty\n", f1);
    fclose(f1);

    f1 = fopen("F1.txt", "r");
    f2 = fopen("F2.txt", "w");
    if (f1 == NULL || f2 == NULL) {
        cout << "Oshibka otkrytiya failov" << endl;
        return 1;
    }

    while (fgets(buf, MAXLINE, f1) != NULL) {
        words = 0;
        inWord = false;
        for (i = 0; buf[i] != '\0'; i++) {
            if (isspace((unsigned char)buf[i])) {
                inWord = false;
            } else if (!inWord) {
                inWord = true;
                words++;
            }
        }
        if (words == 1) {
            fputs(buf, f2);
        }
    }
    fclose(f1);
    fclose(f2);

    f2 = fopen("F2.txt", "r");
    if (f2 == NULL) {
        cout << "Oshibka otkrytiya F2" << endl;
        return 1;
    }

    cout << "Soderzhimoe faila F2:" << endl;
    while (fgets(buf, MAXLINE, f2) != NULL) {
        cout << buf;
        i = 0;
        while (buf[i] != '\0') {
            while (buf[i] != '\0' && isspace((unsigned char)buf[i])) i++;
            start = i;
            while (buf[i] != '\0' && !isspace((unsigned char)buf[i])) i++;
            len = i - start;
            if (len > lenLongest) {
                lenLongest = len;
                strncpy(longest, buf + start, len);
                longest[len] = '\0';
            }
        }
    }
    fclose(f2);

    cout << "Samoe dlinnoe slovo v F2: " << longest << endl;
    return 0;
}