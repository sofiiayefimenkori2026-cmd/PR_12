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

    const char* srcName = "data_c.dat";   // вхідний бінарний файл
    const char* dstName = "result_c.dat"; // результуючий файл (лише x < 0)

    printf("Лабораторна робота № 12.1 (мова C) — Варіант 8\n");
    printf("Переписування компонент, які не можуть бути значеннями sqrt(x) (x < 0)\n\n");

    // 1. Формуємо та показуємо вхідний бінарний файл
    if (!CreateDemoBIN_C(srcName)) {
        printf("Помилка створення вхідного файлу \"%s\"!\n", srcName);
        return 1;
    }
    PrintBIN_C(srcName, "Вхідний бінарний файл");

    // 2. Відбираємо компоненти x < 0 у новий файл
    int copied = ProcessBIN_C(srcName, dstName);
    if (copied < 0) {
        printf("Помилка опрацювання бінарних файлів!\n");
        return 1;
    }

    // 3. Виводимо кількість і вміст результуючого файлу
    printf("\nКількість переписаних компонент (x < 0): %d\n\n", copied);
    PrintBIN_C(dstName, "Результуючий бінарний файл");

    return 0;
}
