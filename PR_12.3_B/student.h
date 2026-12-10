// student.h
// Єфіменко Софія
// Лабораторна робота № 12.3 (Рівень В)
// Оголошення структур даних для бінарного файлу студентів з об'єднанням
// Варіант 8

#pragma once

enum Spec { KN, IN, ME, FI, TN };

// Фіксований розмір рядка гарантує коректний прямий доступ у бінарному файлі (POD)
struct Student {
    char prizv[64];
    int kurs;
    Spec spec;
    int fizyka;
    int matematika;
    union {
        int programuvannya;  // для спеціальності KN
        int chyselni_metody; // для спеціальності IN
        int pedagogika;      // для спеціальностей ME, FI, TN
    };
};
