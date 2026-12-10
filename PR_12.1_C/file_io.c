// file_io.c
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C)
// Реалізація модуля створення та виведення бінарного файлу дійсних чисел
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include "file_io.h"
#include <stdio.h>

// Запис демо-чисел у файл (write)
bool CreateDemoBIN_C(const char* fname) {
    FILE* fout = fopen(fname, "wb"); // відкриття на запис (write)
    if (fout == NULL) {
        return false;
    }

    const double sample[] = {
        -4.50, 0.00, 9.25, -0.75, 16.00,
        -12.40, 2.50, -3.14, 0.01, -8.00
    };
    const size_t count = sizeof(sample) / sizeof(sample[0]);

    for (size_t i = 0; i < count; i++) {
        if (fwrite(&sample[i], sizeof(double), 1, fout) != 1) { // write числа
            fclose(fout);
            return false;
        }
    }

    fclose(fout);
    return true;
}

// Запис чисел із клавіатури (write)
bool CreateBIN_C(const char* fname) {
    FILE* fout = fopen(fname, "wb"); // відкриття на запис (write)
    if (fout == NULL) {
        return false;
    }

    int n = 0;
    printf("Введіть кількість дійсних чисел: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fclose(fout);
        return false;
    }

    for (int i = 0; i < n; i++) {
        double x = 0.0;
        printf("  Число [%d]: ", i + 1);
        if (scanf("%lf", &x) != 1) {
            fclose(fout);
            return false;
        }
        fwrite(&x, sizeof(double), 1, fout); // write числа
    }

    fclose(fout);
    return true;
}

// Читання файлу та вивід на екран (read)
void PrintBIN_C(const char* fname, const char* title) {
    FILE* fin = fopen(fname, "rb"); // відкриття на читання (read)
    if (fin == NULL) {
        printf("Помилка відкриття файлу \"%s\"!\n", fname);
        return;
    }

    printf("%s (%s):\n", title, fname);
    double x = 0.0;
    int count = 0;
    while (fread(&x, sizeof(double), 1, fin) == 1) { // read числа
        printf("  %8.2f", x);
        count++;
        if (count % 5 == 0) {
            printf("\n");
        }
    }
    if (count == 0) {
        printf("  (файл порожній)\n");
    } else if (count % 5 != 0) {
        printf("\n");
    }

    fclose(fin);
}
