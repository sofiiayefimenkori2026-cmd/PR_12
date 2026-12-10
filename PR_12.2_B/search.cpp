// search.cpp
// Єфіменко Софія
// Лабораторна робота № 12.2 (Рівень В)
// Реалізація послідовного пошуку та обчислень безпосередньо у бінарному файлі
// Варіант 8

#include "search.h"
#include <fstream>

using namespace std;

// Завдання 1 (Варіант 8): обчислення середнього балу з кожного з 5 предметів
SubjectAverages CalcSubjectAveragesBIN(const string& fname) {
    SubjectAverages avg{0.0, 0.0, 0.0, 0.0, 0.0};
    ifstream fin(fname, ios::binary);
    if (!fin.is_open()) {
        return avg;
    }

    int sumFiz = 0, sumMat = 0, sumProg = 0, sumChys = 0, sumPed = 0;
    int cntAll = 0, cntProg = 0, cntChys = 0, cntPed = 0;

    Student s{};
    // Читаємо по одному запису Student напряму з файлу (без масиву)
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        cntAll++;
        sumFiz += s.fizyka;
        sumMat += s.matematika;

        // 3-й профільний предмет залежить від спеціальності (зберігається в union)
        if (s.spec == KN) {
            sumProg += s.programuvannya;
            cntProg++;
        } else if (s.spec == IN) {
            sumChys += s.chyselni_metody;
            cntChys++;
        } else {
            sumPed += s.pedagogika;
            cntPed++;
        }
    }

    // Ділимо на відповідні лічильники (уникаємо ділення на 0)
    if (cntAll > 0) {
        avg.fizyka = static_cast<double>(sumFiz) / cntAll;
        avg.matematika = static_cast<double>(sumMat) / cntAll;
    }
    if (cntProg > 0) {
        avg.programuvannya = static_cast<double>(sumProg) / cntProg;
    }
    if (cntChys > 0) {
        avg.chyselni_metody = static_cast<double>(sumChys) / cntChys;
    }
    if (cntPed > 0) {
        avg.pedagogika = static_cast<double>(sumPed) / cntPed;
    }

    return avg; // повертаємо структуру середніх без виведення на екран
}

// Завдання 2 (Варіант 8): підрахунок студентів із оцінкою «5» або «4» з фізики
int CountPhysics4or5BIN(const string& fname) {
    ifstream fin(fname, ios::binary);
    if (!fin.is_open()) {
        return 0;
    }

    int count = 0;
    Student s{};
    // Послідовний перегляд бінарного файлу
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        if (s.fizyka == 4 || s.fizyka == 5) {
            count++;
        }
    }
    return count;
}
