// process.c
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C)
// Реалізація модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include "process.h"
#include <stdio.h>

bool CannotBeSqrtValue_C(double x) {
    // Область значень функції y = sqrt(t) — це [0; +inf),
    // тому не можуть бути значеннями sqrt(t) строго від'ємні числа
    return x < 0.0;
}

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

    // Послідовне опрацювання безпосередньо у файлі без завантаження в масив
    while (fread(&x, sizeof(double), 1, fin) == 1) {
        if (CannotBeSqrtValue_C(x)) {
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
    return copied;
}
