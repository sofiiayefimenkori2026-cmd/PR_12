// process.cpp
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C++)
// Реалізація модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#include "process.h"
#include <fstream>

using namespace std;

// Не може бути значенням sqrt(t), якщо x < 0
bool CannotBeSqrtValue_CPP(double x) {
    return x < 0.0;
}

// Читає srcName (read) і записує x < 0 у dstName (write)
int ProcessBIN_CPP(const string& srcName, const string& dstName) {
    ifstream fin(srcName, ios::binary);  // потік для read
    if (!fin.is_open()) {
        return -1;
    }

    ofstream fout(dstName, ios::binary); // потік для write
    if (!fout.is_open()) {
        return -1;
    }

    double x = 0.0;
    int copied = 0;

    while (fin.read((char*)&x, sizeof(double))) {   // read із src
        if (CannotBeSqrtValue_CPP(x)) {
            fout.write((char*)&x, sizeof(double));  // write у dst
            copied++;
        }
    }

    return fout.good() ? copied : -1;
}
