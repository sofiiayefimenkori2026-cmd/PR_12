// file_io.h
// Єфіменко Софія
// Лабораторна робота № 12.3 (Рівень В)
// Інтерфейс модуля створення, підрахунку та табличного виведення бінарних файлів
// Варіант 8

#pragma once

#include "student.h"
#include <string>

// Формування демонстраційного бінарного файлу студентів
bool CreateDemoBIN(const std::string& fname);

// Формування бінарного файлу студентів із клавіатури (з контролем помилок)
bool CreateBIN(const std::string& fname);

// Визначення кількості записів Student у бінарному файлі через seekg/tellg
int GetRecordCountBIN(const std::string& fname);

// Послідовне виведення бінарного файлу у вигляді 9-стовпцевої таблиці (67 симв.)
void PrintBIN(const std::string& fname, const std::string& title);

// Виведення бінарного файлу у порядку індексного бінарного файлу idxFname (67 симв.)
void PrintIndexSortedBIN(const std::string& dataFname,
                         const std::string& idxFname,
                         const std::string& title);
