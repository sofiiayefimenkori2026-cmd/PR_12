// file_io.cpp
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C++)
// Реалізація модуля створення та виведення бінарного файлу дійсних чисел
// Варіант 8

#include "file_io.h"
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

// Запис демо-чисел у файл (write)
bool CreateDemoBIN_CPP(const string& fname) {
    ofstream fout(fname, ios::binary); // потік для write
    if (!fout.is_open()) {
        return false;
    }

    const double sample[] = {
        -4.50, 0.00, 9.25, -0.75, 16.00,
        -12.40, 2.50, -3.14, 0.01, -8.00
    };
    for (double x : sample) {
        fout.write(reinterpret_cast<const char*>(&x), sizeof(double)); // write числа
    }

    return fout.good();
}

// Запис чисел із клавіатури (write)
bool CreateBIN_CPP(const string& fname) {
    ofstream fout(fname, ios::binary); // потік для write
    if (!fout.is_open()) {
        return false;
    }

    int n = 0;
    cout << "Введіть кількість дійсних чисел: ";
    if (!(cin >> n) || n <= 0) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        double x = 0.0;
        cout << "  Число [" << i + 1 << "]: ";
        if (!(cin >> x)) {
            return false;
        }
        fout.write(reinterpret_cast<const char*>(&x), sizeof(double)); // write числа
    }

    return fout.good();
}

// Читання файлу та вивід на екран (read)
void PrintBIN_CPP(const string& fname, const string& title) {
    ifstream fin(fname, ios::binary); // потік для read
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу \"" << fname << "\"!" << endl;
        return;
    }

    cout << title << " (" << fname << "):" << endl;
    double x = 0.0;
    int count = 0;
    cout << fixed << setprecision(2);
    while (fin.read(reinterpret_cast<char*>(&x), sizeof(double))) { // read числа
        cout << "  " << setw(8) << x;
        count++;
        if (count % 5 == 0) {
            cout << endl;
        }
    }
    if (count == 0) {
        cout << "  (файл порожній)" << endl;
    } else if (count % 5 != 0) {
        cout << endl;
    }
}
