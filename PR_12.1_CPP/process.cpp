// process.cpp
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C++)
// Реалізація модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#include "process.h"
#include <fstream>

using namespace std;

// Умова варіанту 8: значення sqrt(t) завжди >= 0,
// тому НЕ можуть бути значеннями sqrt(t) лише від'ємні числа (x < 0)
bool CannotBeSqrtValue_CPP(double x) {
    return x < 0.0;
}

// Переписує від'ємні числа з srcName у dstName і повертає їх кількість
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

    // Читаємо по одному числу напряму з файлу (масив не використовуємо)
    while (fin.read((char*)&x, sizeof(double))) {
        if (CannotBeSqrtValue_CPP(x)) { // якщо x < 0 — переписуємо у новий файл
            fout.write((char*)&x, sizeof(double));
            copied++;
        }
    }

    return fout.good() ? copied : -1; // повертаємо кількість без виводу на екран
}
