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

// Записуємо демонстраційний набір дійсних чисел у бінарний файл
bool CreateDemoBIN_CPP(const string& fname) {
    ofstream fout(fname, ios::binary); // бінарний потік для запису
    if (!fout.is_open()) {
        return false;
    }

    // Містить і від'ємні, і невід'ємні числа (0.0 теж є значенням sqrt(0))
    const double sample[] = {
        -4.50, 0.00, 9.25, -0.75, 16.00,
        -12.40, 2.50, -3.14, 0.01, -8.00
    };
    for (double x : sample) {
        fout.write(reinterpret_cast<const char*>(&x), sizeof(double));
    }

    return fout.good();
}

// Формування бінарного файлу дійсних чисел вручну з клавіатури
bool CreateBIN_CPP(const string& fname) {
    ofstream fout(fname, ios::binary);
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
        fout.write(reinterpret_cast<const char*>(&x), sizeof(double));
    }

    return fout.good();
}

// Послідовно читаємо числа double з бінарного файлу та виводимо на екран
void PrintBIN_CPP(const string& fname, const string& title) {
    ifstream fin(fname, ios::binary); // бінарний потік для читання
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу \"" << fname << "\"!" << endl;
        return;
    }

    cout << title << " (" << fname << "):" << endl;
    double x = 0.0;
    int count = 0;
    cout << fixed << setprecision(2);
    // Читаємо по одному числу напряму з файлу (без масиву)
    while (fin.read(reinterpret_cast<char*>(&x), sizeof(double))) {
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
