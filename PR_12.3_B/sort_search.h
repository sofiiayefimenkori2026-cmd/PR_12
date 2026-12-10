// sort_search.h
// Єфіменко Софія
// Лабораторна робота № 12.3 (Рівень В)
// Інтерфейс модуля фізичного, індексного впорядкування та бінарного пошуку у файлі
// Варіант 8

#pragma once

#include "student.h"
#include <string>

// Умова порядку Варіанту 8:
// 1) курс (зрост.) -> 2) оцінка 3-го предмету (зрост.) -> 3) прізвище (спад.)
bool ShouldPrecede(const Student& a, const Student& b);

// 1. Фізичне впорядкування безпосередньо у бінарному файлі (без масиву в пам'яті)
bool PhysicalSortBIN(const std::string& fname);

// 2. Побудова індексного бінарного файлу idxFname без модифікації dataFname
bool IndexSortBIN(const std::string& dataFname, const std::string& idxFname);

// 3. Бінарний пошук у фізично впорядкованому бінарному файлі.
// Повертає 0-базовий індекс запису або -1, якщо запис не знайдено.
int BinSearchBIN(const std::string& fname,
                 const std::string& prizv,
                 int kurs,
                 int thirdMark);
