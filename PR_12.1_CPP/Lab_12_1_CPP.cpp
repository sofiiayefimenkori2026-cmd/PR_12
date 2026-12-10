// Lab_12_1_CPP.cpp
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C++)
// Бінарні файли дійсних чисел: відбір компонент, що не можуть бути значеннями sqrt(x)
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#if defined(_WIN32)
#include <Windows.h>
#endif

#include "file_io.h"
#include "process.h"

using namespace std;

int main() {
#if defined(_WIN32)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    const string srcName = "data_cpp.dat";   // вхідний бінарний файл
    const string dstName = "result_cpp.dat"; // результуючий файл (лише x < 0)

    cout << "Лабораторна робота № 12.1 (мова C++) — Варіант 8" << endl;
    cout << "Переписування компонент, які не можуть бути значеннями sqrt(x) (x < 0)\n" << endl;

    // 1. Формуємо та показуємо вхідний бінарний файл
    if (!CreateDemoBIN_CPP(srcName)) {
        cout << "Помилка створення вхідного файлу \"" << srcName << "\"!" << endl;
        return 1;
    }
    PrintBIN_CPP(srcName, "Вхідний бінарний файл");

    // 2. Відбираємо компоненти x < 0 у новий файл
    int copied = ProcessBIN_CPP(srcName, dstName);
    if (copied < 0) {
        cout << "Помилка опрацювання бінарних файлів!" << endl;
        return 1;
    }

    // 3. Виводимо кількість і вміст результуючого файлу
    cout << "\nКількість переписаних компонент (x < 0): " << copied << "\n" << endl;
    PrintBIN_CPP(dstName, "Результуючий бінарний файл");

    return 0;
}
