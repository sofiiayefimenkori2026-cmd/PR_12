// file_io.h
// Єфіменко Софія
// Лабораторна робота № 12.1 (мова C++)
// Інтерфейс модуля створення та виведення бінарного файлу дійсних чисел
// Варіант 8

#pragma once

#include <string>

// Формування бінарного файлу демонстраційними дійсними числами
bool CreateDemoBIN_CPP(const std::string& fname);

// Формування бінарного файлу дійсних чисел із клавіатури
bool CreateBIN_CPP(const std::string& fname);

// Послідовне виведення вмісту бінарного файлу дійсних чисел на екран
void PrintBIN_CPP(const std::string& fname, const std::string& title);
