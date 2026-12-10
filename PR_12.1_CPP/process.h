// process.h
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C++)
// Інтерфейс модуля фільтрації бінарного файлу дійсних чисел
// Варіант 8

#pragma once

#include <string>

// Повертає true, якщо число x не може бути значенням функції sqrt(t) (тобто x < 0)
bool CannotBeSqrtValue_CPP(double x);

// Переписує з бінарного файлу srcName у dstName компоненти, що не можуть бути значеннями sqrt(t).
// Повертає кількість записаних компонент або -1 у разі помилки відкриття файлу.
int ProcessBIN_CPP(const std::string& srcName, const std::string& dstName);
