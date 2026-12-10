// file_io.h
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C)
// Інтерфейс модуля створення та виведення бінарного файлу дійсних чисел
// Варіант 8

#ifndef FILE_IO_12_1_C_H
#define FILE_IO_12_1_C_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Формування бінарного файлу демонстраційними дійсними числами
bool CreateDemoBIN_C(const char* fname);

// Формування бінарного файлу дійсних чисел із клавіатури
bool CreateBIN_C(const char* fname);

// Послідовне виведення вмісту бінарного файлу дійсних чисел на екран
void PrintBIN_C(const char* fname, const char* title);

#ifdef __cplusplus
}
#endif

#endif // FILE_IO_12_1_C_H
