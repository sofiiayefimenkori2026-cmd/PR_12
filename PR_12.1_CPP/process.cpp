// process.cpp
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C++)
// Реалізація модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#include "process.h"
#include <fstream>

using namespace std;

bool CannotBeSqrtValue_CPP(double x) {
    // Область значень функції y = sqrt(t) — це [0; +inf),
    // тому не можуть бути значеннями sqrt(t) строго від'ємні числа
    return x < 0.0;
}

int ProcessBIN_CPP(const string& srcName, const string& dstName) {
    ifstream fin(srcName, ios::binary);
    if (!fin.is_open()) {
        return -1;
    }

    ofstream fout(dstName, ios::binary);
    if (!fout.is_open()) {
        return -1;
    }

    double x = 0.0;
    int copied = 0;

    // Послідовне опрацювання безпосередньо у файлі без завантаження в масив
    while (fin.read(reinterpret_cast<char*>(&x), sizeof(double))) {
        if (CannotBeSqrtValue_CPP(x)) {
            fout.write(reinterpret_cast<const char*>(&x), sizeof(double));
            copied++;
        }
    }

    return fout.good() ? copied : -1;
}
