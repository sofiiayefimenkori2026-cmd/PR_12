// Lab_12_1_C.c
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C)
// Бінарні файли дійсних чисел: відбір компонент, що не можуть бути значеннями sqrt(x)
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#if defined(_WIN32)
#include <Windows.h>
#endif

#include "file_io.h"
#include "process.h"

int main(void) {
#if defined(_WIN32)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    const char* srcName = "data_c.dat";
    const char* dstName = "result_c.dat";

    printf("Лабораторна робота № 12.1 (мова C) — Варіант 8\n");
    printf("Переписування компонент, які не можуть бути значеннями sqrt(x) (x < 0)\n\n");

    // Створення (write) та вивід (read) вхідного файлу
    if (!CreateDemoBIN_C(srcName)) {
        printf("Помилка створення вхідного файлу \"%s\"!\n", srcName);
        return 1;
    }
    PrintBIN_C(srcName, "Вхідний бінарний файл");

    // Фільтрація x < 0 (read -> write)
    int copied = ProcessBIN_C(srcName, dstName);
    if (copied < 0) {
        printf("Помилка опрацювання бінарних файлів!\n");
        return 1;
    }

    // Вивід результату (read)
    printf("\nКількість переписаних компонент (x < 0): %d\n\n", copied);
    PrintBIN_C(dstName, "Результуючий бінарний файл");

    return 0;
}
