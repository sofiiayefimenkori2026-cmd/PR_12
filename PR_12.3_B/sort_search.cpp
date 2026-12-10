// sort_search.cpp
// Єфіменко Софія
// Лабораторна робота № 12.3 (Рівень В)
// Реалізація прямого фізичного, індексного сортування та бінарного пошуку у файлі
// Варіант 8

#include "sort_search.h"
#include <cstring>
#include <fstream>

using namespace std;

// Допоміжні функції прямого доступу до записів бінарного файлу
static Student ReadRecord(istream& fin, int index) {
    Student s{};
    fin.clear();
    fin.seekg(static_cast<streamoff>(index) * static_cast<streamoff>(sizeof(Student)));
    fin.read(reinterpret_cast<char*>(&s), sizeof(Student));
    return s;
}

static void WriteRecord(ostream& fout, int index, const Student& s) {
    fout.clear();
    fout.seekp(static_cast<streamoff>(index) * static_cast<streamoff>(sizeof(Student)));
    fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
}

static void SwapRecords(fstream& f, int i, int j) {
    Student a = ReadRecord(f, i);
    Student b = ReadRecord(f, j);
    WriteRecord(f, i, b);
    WriteRecord(f, j, a);
}

static int ReadIndex(istream& fin, int pos) {
    int val = 0;
    fin.clear();
    fin.seekg(static_cast<streamoff>(pos) * static_cast<streamoff>(sizeof(int)));
    fin.read(reinterpret_cast<char*>(&val), sizeof(int));
    return val;
}

static void WriteIndex(ostream& fout, int pos, int val) {
    fout.clear();
    fout.seekp(static_cast<streamoff>(pos) * static_cast<streamoff>(sizeof(int)));
    fout.write(reinterpret_cast<const char*>(&val), sizeof(int));
}

static void SwapIndices(fstream& idxFile, int i, int j) {
    int a = ReadIndex(idxFile, i);
    int b = ReadIndex(idxFile, j);
    WriteIndex(idxFile, i, b);
    WriteIndex(idxFile, j, a);
}

// Умова впорядкування (Варіант 8, Рівень В):
// 1) курс (зрост.) -> 2) оцінка 3-го профільного предмету (зрост.) -> 3) прізвище (спад.)
bool ShouldPrecede(const Student& a, const Student& b) {
    if (a.kurs != b.kurs) {
        return a.kurs < b.kurs;
    }
    if (a.programuvannya != b.programuvannya) { // спільна область пам'яті union
        return a.programuvannya < b.programuvannya;
    }
    return strcmp(a.prizv, b.prizv) > 0;
}

static int CompareWithKey(const Student& s, int kurs, int thirdMark, const char* prizv) {
    if (s.kurs != kurs) {
        return (s.kurs < kurs) ? -1 : 1;
    }
    if (s.programuvannya != thirdMark) {
        return (s.programuvannya < thirdMark) ? -1 : 1;
    }
    int cmp = strcmp(s.prizv, prizv);
    if (cmp > 0) return -1; // спадний порядок прізвищ
    if (cmp < 0) return 1;
    return 0;
}

bool PhysicalSortBIN(const string& fname) {
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f.is_open()) {
        return false;
    }

    f.seekg(0, ios::end);
    int n = static_cast<int>(f.tellg() / static_cast<streamoff>(sizeof(Student)));

    for (int i0 = 0; i0 < n - 1; i0++) {
        bool swapped = false;
        for (int i1 = 0; i1 < n - i0 - 1; i1++) {
            Student leftRec = ReadRecord(f, i1);
            Student rightRec = ReadRecord(f, i1 + 1);
            if (ShouldPrecede(rightRec, leftRec)) {
                SwapRecords(f, i1, i1 + 1);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }

    f.flush();
    return f.good();
}

bool IndexSortBIN(const string& dataFname, const string& idxFname) {
    ifstream dataFile(dataFname, ios::binary);
    if (!dataFile.is_open()) {
        return false;
    }

    dataFile.seekg(0, ios::end);
    int n = static_cast<int>(dataFile.tellg() / static_cast<streamoff>(sizeof(Student)));

    {
        ofstream initIdx(idxFname, ios::binary);
        if (!initIdx.is_open()) {
            return false;
        }
        for (int i = 0; i < n; i++) {
            initIdx.write(reinterpret_cast<const char*>(&i), sizeof(int));
        }
    }

    fstream idxFile(idxFname, ios::binary | ios::in | ios::out);
    if (!idxFile.is_open()) {
        return false;
    }

    // Впорядкування індексного файлу безпосередньо на диску без масиву
    for (int i0 = 0; i0 < n - 1; i0++) {
        bool swapped = false;
        for (int i1 = 0; i1 < n - i0 - 1; i1++) {
            int posLeft = ReadIndex(idxFile, i1);
            int posRight = ReadIndex(idxFile, i1 + 1);
            Student recLeft = ReadRecord(dataFile, posLeft);
            Student recRight = ReadRecord(dataFile, posRight);
            if (ShouldPrecede(recRight, recLeft)) {
                SwapIndices(idxFile, i1, i1 + 1);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }

    idxFile.flush();
    return idxFile.good();
}

int BinSearchBIN(const string& fname,
                 const string& prizv,
                 int kurs,
                 int thirdMark) {
    ifstream fin(fname, ios::binary);
    if (!fin.is_open()) {
        return -1;
    }

    fin.seekg(0, ios::end);
    int n = static_cast<int>(fin.tellg() / static_cast<streamoff>(sizeof(Student)));
    int L = 0;
    int R = n - 1;

    while (L <= R) {
        int m = L + (R - L) / 2;
        Student midRec = ReadRecord(fin, m);
        int cmp = CompareWithKey(midRec, kurs, thirdMark, prizv.c_str());
        if (cmp == 0) {
            return m;
        }
        if (cmp < 0) {
            L = m + 1;
        } else {
            R = m - 1;
        }
    }

    return -1;
}
