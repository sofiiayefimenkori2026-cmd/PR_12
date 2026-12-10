// Lab_12_3_B.cpp
// Єфіменко Софія
// Лабораторна робота № 12.3 (Рівень В)
// Впорядкування та бінарний пошук у бінарному файлі структур з об'єднаннями
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <limits>
#include <string>
#if defined(_WIN32)
#include <Windows.h>
#endif

#include "student.h"
#include "file_io.h"
#include "sort_search.h"

using namespace std;

int main() {
#if defined(_WIN32)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    string dataFname = "students_12_3.dat";
    string idxFname  = "students_12_3.idx";

    cout << "Лабораторна робота № 12.3 (Рівень В) — Варіант 8" << endl;
    cout << "Фізичне, індексне впорядкування та бінарний пошук у бінарному файлі" << endl;

    // Автоматична демонстрація всіх 3 завдань Варіанту 8 одразу після запуску:
    // 1) початковий файл -> 2) індексний файл -> 3) фізичне сортування -> 4) бінарний пошук
    CreateDemoBIN(dataFname);
    PrintBIN(dataFname, "[1] Початковий бінарний файл (" + dataFname + "):");

    IndexSortBIN(dataFname, idxFname);
    PrintIndexSortedBIN(dataFname, idxFname,
                        "[2] Індексне впорядкування (файл індексів " + idxFname + "):");

    PhysicalSortBIN(dataFname);
    PrintBIN(dataFname, "[3] Фізичне впорядкування (курс +, 3-я оц. +, прізв. -):");

    // Шукаємо існуючого студента після фізичного впорядкування
    const string demoPrizv = "Шевченко";
    const int demoKurs = 2;
    const int demoMark = 5;
    int foundAuto = BinSearchBIN(dataFname, demoPrizv, demoKurs, demoMark);
    cout << "\n[4] Автоматичний бінарний пошук (" << demoPrizv
         << ", курс " << demoKurs << ", оцінка 3-го предм. " << demoMark << "):" << endl;
    if (foundAuto != -1) {
        cout << "  Студента ЗНАЙДЕНО у впорядкованому файлі під номером "
             << foundAuto + 1 << "." << endl;
    } else {
        cout << "  Студента НЕ знайдено." << endl;
    }

    // Інтерактивне меню (для швидкого виходу достатньо натиснути Enter або 0)
    int menuItem = 0;
    do {
        cout << "\n================= МЕНЮ =================" << endl;
        cout << "  [1] - Створити бінарний файл з клавіатури" << endl;
        cout << "  [2] - Вивести бінарний файл на екран" << endl;
        cout << "  [3] - Фізичне впорядкування файлу" << endl;
        cout << "  [4] - Індексне впорядкування та вивід" << endl;
        cout << "  [5] - Бінарний пошук студента у файлі" << endl;
        cout << "  [6] - Автозаповнення демо-файлу" << endl;
        cout << "  [0] - Вихід (або просто Enter)" << endl;
        cout << "========================================" << endl;
        cout << "Ваш вибір: ";

        string choiceLine;
        if (!getline(cin, choiceLine) || choiceLine.empty()) {
            menuItem = 0;
        } else {
            try {
                menuItem = stoi(choiceLine);
            } catch (...) {
                menuItem = -1;
            }
        }

        switch (menuItem) {
        case 1: {
            cout << "Введіть ім'я файлу (Enter для " << dataFname << "): ";
            string customName;
            getline(cin, customName);
            if (!customName.empty()) {
                dataFname = customName;
                idxFname = customName + ".idx";
            }
            if (CreateBIN(dataFname)) {
                cout << "Файл \"" << dataFname << "\" успішно створено." << endl;
            } else {
                cout << "Помилка створення файлу!" << endl;
            }
            break;
        }
        case 2:
            PrintBIN(dataFname, "Вміст бінарного файлу (" + dataFname + "):");
            break;
        case 3:
            if (PhysicalSortBIN(dataFname)) {
                PrintBIN(dataFname, "Фізично впорядкований файл (" + dataFname + "):");
            } else {
                cout << "Помилка впорядкування файлу!" << endl;
            }
            break;
        case 4:
            if (IndexSortBIN(dataFname, idxFname)) {
                PrintIndexSortedBIN(dataFname, idxFname,
                                    "Індексно впорядкований вивід (" + idxFname + "):");
            } else {
                cout << "Помилка побудови індексного файлу!" << endl;
            }
            break;
        case 5: {
            string searchPrizv;
            int searchKurs = 0;
            int searchMark = 0;
            cout << "\n--- Бінарний пошук у файлі ---" << endl;
            cout << "Введіть прізвище: ";
            getline(cin >> ws, searchPrizv);
            cout << "Введіть курс (1..6): ";
            if (!(cin >> searchKurs)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Помилка введення курсу!" << endl;
                break;
            }
            cout << "Введіть оцінку з 3-го (профільного) предмету (2..5): ";
            if (!(cin >> searchMark)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Помилка введення оцінки!" << endl;
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            int idx = BinSearchBIN(dataFname, searchPrizv, searchKurs, searchMark);
            if (idx != -1) {
                cout << "Студента ЗНАЙДЕНО у файлі під номером " << idx + 1 << "." << endl;
            } else {
                cout << "Студента НЕ знайдено (переконайтеся, що файл впорядковано [3])." << endl;
            }
            break;
        }
        case 6:
            CreateDemoBIN(dataFname);
            PrintBIN(dataFname, "Автозаповнений файл (" + dataFname + "):");
            break;
        case 0:
            cout << "\nЗавершення роботи програми." << endl;
            break;
        default:
            cout << "Помилкове значення! Виберіть пункт від 0 до 6." << endl;
            break;
        }
    } while (menuItem != 0);

    return 0;
}
