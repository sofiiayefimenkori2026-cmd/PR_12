// file_io.cpp
// Єфіменко Софія
// Лабораторна робота № 12.3 (Рівень В)
// Реалізація формування та табличного виведення бінарних файлів (67 симв.)
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include "file_io.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

static bool IsCombiningMark(const string& s, size_t pos) {
    if (pos + 1 >= s.size()) return false;
    unsigned char b0 = static_cast<unsigned char>(s[pos]);
    unsigned char b1 = static_cast<unsigned char>(s[pos + 1]);
    return (b0 == 0xCC && b1 >= 0x80 && b1 <= 0xBF) ||
           (b0 == 0xCD && b1 >= 0x80 && b1 <= 0xAF);
}

// Вирівнювання тексту по ширині клітинки з урахуванням кирилиці (UTF-8)
static string FitCell(const string& raw, int width, bool rightAlign) {
    string out;
    int visible = 0;
    size_t i = 0;
    while (i < raw.size()) {
        unsigned char c = static_cast<unsigned char>(raw[i]);
        if (c == '\r' || c == '\n') { i++; continue; }
        if (c == '\t') {
            if (visible < width) { out.push_back(' '); visible++; }
            i++;
            continue;
        }
#if defined(_WIN32)
        if (visible < width) { out.push_back(static_cast<char>(c)); visible++; }
        i++;
#else
        size_t charLen = 1;
        if ((c & 0xE0) == 0xC0) charLen = 2;
        else if ((c & 0xF0) == 0xE0) charLen = 3;
        else if ((c & 0xF8) == 0xF0) charLen = 4;
        if (i + charLen > raw.size()) charLen = raw.size() - i;

        bool comb = (charLen == 2 && IsCombiningMark(raw, i));
        if (comb) {
            if (!out.empty()) out.append(raw, i, charLen);
        } else {
            if (visible >= width) break;
            out.append(raw, i, charLen);
            visible++;
        }
        i += charLen;
#endif
    }
    int pad = width - visible;
    if (pad <= 0) return out;
    return rightAlign ? (string(pad, ' ') + out) : (out + string(pad, ' '));
}

// Безпечне зчитування цілого числа у діапазоні (контроль помилок користувача)
static int ReadIntRange(const string& prompt, int minVal, int maxVal) {
    int val = 0;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "    Помилка: введіть ціле число від " << minVal << " до " << maxVal << "!" << endl;
    }
}

static Student MakeStudent(const char* prizv, int kurs, Spec spec,
                           int fiz, int mat, int thirdMark) {
    Student s{};
    strncpy(s.prizv, prizv, sizeof(s.prizv) - 1);
    s.prizv[sizeof(s.prizv) - 1] = '\0';
    s.kurs = kurs;
    s.spec = spec;
    s.fizyka = fiz;
    s.matematika = mat;
    s.programuvannya = thirdMark; // спільна область пам'яті union
    return s;
}

static void PrintTableHeader(const string& title) {
    const string eqLine(67, '=');
    const string dashLine(67, '-');
    cout << "\n" << title << "\n";
    cout << eqLine << "\n";
    cout << "| " << FitCell("№", 2, true)
         << " | " << FitCell("Прізвище", 10, false)
         << " | " << FitCell("Кр", 2, true)
         << " | " << FitCell("Спец.", 10, false)
         << " | " << FitCell("Фіз", 3, true)
         << " | " << FitCell("Мат", 3, true)
         << " | " << FitCell("Прг", 3, true)
         << " | " << FitCell("Ч.м", 3, true)
         << " | " << FitCell("Пед", 3, true)
         << " |\n";
    cout << dashLine << "\n";
}

static void PrintStudentRow(int rowNum, const Student& s) {
    static const string specTable[5] = {
        "Комп.науки", "Інформат.", "Мат. і ек.", "Фіз. і інф", "Труд.навч."
    };
    int thirdMark = s.programuvannya;
    cout << "| " << FitCell(to_string(rowNum), 2, true)
         << " | " << FitCell(s.prizv, 10, false)
         << " | " << FitCell(to_string(s.kurs), 2, true)
         << " | " << FitCell(specTable[s.spec], 10, false)
         << " | " << FitCell(to_string(s.fizyka), 3, true)
         << " | " << FitCell(to_string(s.matematika), 3, true)
         << " | " << FitCell(s.spec == KN ? to_string(thirdMark) : "-", 3, true)
         << " | " << FitCell(s.spec == IN ? to_string(thirdMark) : "-", 3, true)
         << " | " << FitCell(s.spec > IN  ? to_string(thirdMark) : "-", 3, true)
         << " |\n";
}

bool CreateDemoBIN(const string& fname) {
    ofstream fout(fname, ios::binary);
    if (!fout.is_open()) {
        return false;
    }

    // Набір студентів демонструє всі 3 ключі сортування:
    // курс (зрост.), оцінка 3-го предмету (зрост.), прізвище (спад.)
    const Student demo[] = {
        MakeStudent("Коваль",    3, ME, 4, 4, 5),
        MakeStudent("Бойко",     2, KN, 5, 5, 5),
        MakeStudent("Сидоренко", 1, IN, 4, 5, 4),
        MakeStudent("Шевченко",  2, FI, 5, 4, 5),
        MakeStudent("Петренко",  2, KN, 3, 4, 4),
        MakeStudent("Мельник",   1, TN, 4, 3, 3)
    };

    for (const Student& s : demo) {
        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    }
    return fout.good();
}

// Формування бінарного файлу вручну з клавіатури
bool CreateBIN(const string& fname) {
    ofstream fout(fname, ios::binary);
    if (!fout.is_open()) {
        return false;
    }

    static const string profSubjectName[5] = {
        "програмування", "чисельних методів", "педагогіки", "педагогіки", "педагогіки"
    };

    int n = ReadIntRange("Введіть кількість студентів (1..100): ", 1, 100);
    for (int i = 0; i < n; i++) {
        Student s{};
        string prizvStr;
        cout << "\nСтудент № " << i + 1 << ":" << endl;
        cout << "  Прізвище: ";
        getline(cin >> ws, prizvStr);
        strncpy(s.prizv, prizvStr.c_str(), sizeof(s.prizv) - 1);
        s.prizv[sizeof(s.prizv) - 1] = '\0';

        s.kurs = ReadIntRange("  Курс (1..6): ", 1, 6);
        int ispec = ReadIntRange(
            "  Спеціальність (0-КН, 1-Інф., 2-Мат.ек., 3-Фіз.інф., 4-Труд.навч.): ", 0, 4);
        s.spec = static_cast<Spec>(ispec);
        s.fizyka = ReadIntRange("  Оцінка з фізики (2..5): ", 2, 5);
        s.matematika = ReadIntRange("  Оцінка з математики (2..5): ", 2, 5);
        s.programuvannya = ReadIntRange(
            "  Оцінка з " + profSubjectName[s.spec] + " (2..5): ", 2, 5);

        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return fout.good();
}

// Визначення кількості записів у файлі: розмір файлу в байтах / sizeof(Student)
int GetRecordCountBIN(const string& fname) {
    ifstream fin(fname, ios::binary);
    if (!fin.is_open()) {
        return 0;
    }
    fin.seekg(0, ios::end);
    streamoff bytes = fin.tellg();
    if (bytes <= 0) {
        return 0;
    }
    return static_cast<int>(bytes / static_cast<streamoff>(sizeof(Student)));
}

// Послідовний вивід бінарного файлу у вигляді таблиці (Рівень В)
void PrintBIN(const string& fname, const string& title) {
    ifstream fin(fname, ios::binary);
    if (!fin.is_open()) {
        cout << "Помилка відкриття файлу \"" << fname << "\"!" << endl;
        return;
    }

    PrintTableHeader(title);
    Student s{};
    int row = 0;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        row++;
        PrintStudentRow(row, s);
    }
    cout << string(67, '=') << "\n";
}

// Вивід студентів у порядку індексного файлу idxFname через прямий доступ seekg
void PrintIndexSortedBIN(const string& dataFname,
                         const string& idxFname,
                         const string& title) {
    ifstream dataFile(dataFname, ios::binary);
    ifstream idxFile(idxFname, ios::binary);
    if (!dataFile.is_open() || !idxFile.is_open()) {
        cout << "Помилка відкриття файлу даних або індексного файлу!" << endl;
        return;
    }

    PrintTableHeader(title);
    int recIdx = 0;
    int row = 0;
    while (idxFile.read(reinterpret_cast<char*>(&recIdx), sizeof(int))) {
        dataFile.clear();
        dataFile.seekg(static_cast<streamoff>(recIdx) * static_cast<streamoff>(sizeof(Student)));
        Student s{};
        if (dataFile.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
            row++;
            PrintStudentRow(row, s);
        }
    }
    cout << string(67, '=') << "\n";
}
