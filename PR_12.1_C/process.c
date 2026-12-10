// process.c
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C)
// Реалізація модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include "process.h"
#include <stdio.h>

// Не може бути значенням sqrt(t), якщо x < 0
bool CannotBeSqrtValue_C(double x) {
    return x < 0.0;
}

// Читає srcName (read) і записує x < 0 у dstName (write)
int ProcessBIN_C(const char* srcName, const char* dstName) {
    FILE* fin = fopen(srcName, "rb");  // відкриття на read
    if (fin == NULL) {
        return -1;
    }

    FILE* fout = fopen(dstName, "wb"); // відкриття на write
    if (fout == NULL) {
        fclose(fin);
        return -1;
    }

    double x = 0.0;
    int copied = 0;

    while (fread(&x, sizeof(double), 1, fin) == 1) {     // read із src
        if (CannotBeSqrtValue_C(x)) {
            if (fwrite(&x, sizeof(double), 1, fout) != 1) { // write у dst
                fclose(fin);
                fclose(fout);
                return -1;
            }
            copied++;
        }
    }

    fclose(fin);
    fclose(fout);
    return copied;
}
