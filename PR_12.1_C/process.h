// process.h
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C)
// Інтерфейс модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#ifndef PROCESS_12_1_C_H
#define PROCESS_12_1_C_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Повертає true, якщо число x не може бути значенням функції sqrt(t) (тобто x < 0)
bool CannotBeSqrtValue_C(double x);

// Переписує з бінарного файлу srcName у dstName компоненти, що не можуть бути значеннями sqrt(t).
// Повертає кількість записаних компонент або -1 у разі помилки відкриття файлу.
int ProcessBIN_C(const char* srcName, const char* dstName);

#ifdef __cplusplus
}
#endif

#endif // PROCESS_12_1_C_H
