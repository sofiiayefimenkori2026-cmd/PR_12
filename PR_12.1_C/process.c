// process.c
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C)
// Реалізація модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include "process.h"
#include <stdio.h>

// Умова варіанту 8: значення sqrt(t) завжди >= 0,
// тому НЕ можуть бути значеннями sqrt(t) лише від'ємні числа (x < 0)
bool CannotBeSqrtValue_C(double x) {
    return x < 0.0;
}

// Переписує від'ємні числа з srcName у dstName і повертає їх кількість
int ProcessBIN_C(const char* srcName, const char* dstName) {
    FILE* fin = fopen(srcName, "rb");
    if (fin == NULL) {
        return -1;
    }

    FILE* fout = fopen(dstName, "wb");
    if (fout == NULL) {
        fclose(fin);
        return -1;
    }

    double x = 0.0;
    int copied = 0;

    // Читаємо по одному числу напряму з файлу (масив не використовуємо)
    while (fread(&x, sizeof(double), 1, fin) == 1) {
        if (CannotBeSqrtValue_C(x)) { // якщо x < 0 — переписуємо у новий файл
            if (fwrite(&x, sizeof(double), 1, fout) != 1) {
                fclose(fin);
                fclose(fout);
                return -1;
            }
            copied++;
        }
    }

    fclose(fin);
    fclose(fout);
    return copied; // повертаємо результат, не виводячи його на екран
}
