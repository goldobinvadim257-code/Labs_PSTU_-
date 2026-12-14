#include <iostream>
#include <fstream>
using namespace std;

struct point {
    int key;
    point *next;
    point *prev;
};

point* make_point(int n) {
    point *first, *p;
    first = NULL;
    for (int i = 1; i <= n; i++) {
        p = new point;
        p->key = rand() % 20;
        p->next = NULL;
        p->prev = NULL;
        if (first == NULL) {
            first = p;
        } else {
            point *q = first;
            while (q->next != NULL) {
                q = q->next;
            }
            q->next = p;
            p->prev = q;
        }
    }
    return first;
}

point* add_end(point *first, int val) {
    point *p = new point;
    p->key = val;
    p->next = NULL;
    p->prev = NULL;
    if (first == NULL) {
        return p;
    }
    point *q = first;
    while (q->next != NULL) {
        q = q->next;
    }
    q->next = p;
    p->prev = q;
    return first;
}

point* del_before(point *first, int num, int k) {
    int i, j;
    for (j = 0; j < k; j++) {
        point *q = first;
        for (i = 1; i < num - 1; i++) {
            if (q == NULL) break;
            q = q->next;
        }
        if (q == NULL) break;
        if (q->next == NULL) break;
        point *r = q->next;
        q->next = r->next;
        if (r->next != NULL) {
            r->next->prev = q;
        }
        delete r;
    }
    return first;
}

void print_point(point *first) {
    if (first == NULL) {
        cout << "Spisok pustoi" << endl;
        return;
    }
    point *p = first;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void save_point(point *first, const char *name) {
    ofstream f(name);
    point *p = first;
    while (p != NULL) {
        f << p->key << endl;
        p = p->next;
    }
    f.close();
}

point* load_point(const char *name) {
    ifstream f(name);
    point *first = NULL;
    int val;
    while (f >> val) {
        first = add_end(first, val);
    }
    f.close();
    return first;
}

void destroy(point *first) {
    point *p = first;
    while (p != NULL) {
        point *q = p->next;
        delete p;
        p = q;
    }
}

int main() {
    point *first;
    int n, k, num, i;

    cout << "Vvedite kolichestvo elementov: ";
    cin >> n;

    first = make_point(n);

    cout << "Ishodnyi spisok:" << endl;
    print_point(first);

    cout << "Vvedite K: ";
    cin >> k;
    cout << "Vvedite nomer elementa: ";
    cin >> num;

    first = del_before(first, num, k);

    cout << "Spisok posle udaleniya K elementov:" << endl;
    print_point(first);

    for (i = 0; i < k; i++) {
        first = add_end(first, rand() % 20);
    }

    cout << "Spisok posle dobavleniya K elementov v konec:" << endl;
    print_point(first);

    save_point(first, "list.txt");
    destroy(first);

    cout << "Posle udaleniya:" << endl;
    print_point(NULL);

    first = load_point("list.txt");
    cout << "Vosstanovlennyi spisok:" << endl;
    print_point(first);

    destroy(first);

    return 0;
}