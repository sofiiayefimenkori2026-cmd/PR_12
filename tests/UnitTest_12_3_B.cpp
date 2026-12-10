// UnitTest_12_3_B.cpp
// Єфіменко Софія
// Модульний тест (doctest) для Лабораторної роботи № 12.3 (Рівень В)
// Варіант 8

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../PR_12.3_B/student.h"
#include "../PR_12.3_B/file_io.h"
#include "../PR_12.3_B/sort_search.h"
#include <cstdio>
#include <cstring>
#include <fstream>

static Student MakeRec(const char* name, int kurs, Spec spec,
                       int fiz, int mat, int third) {
    Student s{};
    std::strncpy(s.prizv, name, sizeof(s.prizv) - 1);
    s.kurs = kurs;
    s.spec = spec;
    s.fizyka = fiz;
    s.matematika = mat;
    s.programuvannya = third;
    return s;
}

TEST_CASE("IndexSortBIN: побудова індексного файлу без зміни вихідного") {
    const std::string dataFname = "ut_12_3_data.dat";
    const std::string idxFname  = "ut_12_3_idx.idx";

    {
        std::ofstream fout(dataFname, std::ios::binary);
        const Student list[] = {
            MakeRec("Коваль",    3, ME, 4, 4, 5), // idx 0 -> pos 4
            MakeRec("Бойко",     2, KN, 5, 5, 5), // idx 1 -> pos 3 (після Шевченко!)
            MakeRec("Мельник",   1, TN, 4, 3, 3), // idx 2 -> pos 0
            MakeRec("Шевченко",  2, FI, 5, 4, 5), // idx 3 -> pos 2 (прізвище спад.)
            MakeRec("Петренко",  2, KN, 3, 4, 4)  // idx 4 -> pos 1
        };
        for (const Student& s : list) {
            fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));
        }
    }

    REQUIRE(IndexSortBIN(dataFname, idxFname));

    std::ifstream idxIn(idxFname, std::ios::binary);
    int order[5] = {-1, -1, -1, -1, -1};
    for (int i = 0; i < 5; i++) {
        idxIn.read(reinterpret_cast<char*>(&order[i]), sizeof(int));
    }
    CHECK(order[0] == 2); // Мельник (курс 1, оц 3)
    CHECK(order[1] == 4); // Петренко (курс 2, оц 4)
    CHECK(order[2] == 3); // Шевченко (курс 2, оц 5, прізв > Бойко)
    CHECK(order[3] == 1); // Бойко (курс 2, оц 5)
    CHECK(order[4] == 0); // Коваль (курс 3, оц 5)

    // Вихідний файл не змінився (перший запис усе ще Коваль)
    std::ifstream dataIn(dataFname, std::ios::binary);
    Student first{};
    dataIn.read(reinterpret_cast<char*>(&first), sizeof(Student));
    CHECK(std::strcmp(first.prizv, "Коваль") == 0);

    std::remove(dataFname.c_str());
    std::remove(idxFname.c_str());
}

TEST_CASE("PhysicalSortBIN і BinSearchBIN: фізичне впорядкування та бінарний пошук") {
    const std::string fname = "ut_12_3_phys.dat";
    REQUIRE(CreateDemoBIN(fname));
    CHECK(GetRecordCountBIN(fname) == 6);

    REQUIRE(PhysicalSortBIN(fname));

    // Очікуваний порядок після фізичного сортування:
    // 0: Мельник (1, 3), 1: Сидоренко (1, 4), 2: Петренко (2, 4),
    // 3: Шевченко (2, 5), 4: Бойко (2, 5), 5: Коваль (3, 5)
    CHECK(BinSearchBIN(fname, "Мельник",   1, 3) == 0);
    CHECK(BinSearchBIN(fname, "Сидоренко", 1, 4) == 1);
    CHECK(BinSearchBIN(fname, "Петренко",  2, 4) == 2);
    CHECK(BinSearchBIN(fname, "Шевченко",  2, 5) == 3);
    CHECK(BinSearchBIN(fname, "Бойко",     2, 5) == 4);
    CHECK(BinSearchBIN(fname, "Коваль",    3, 5) == 5);
    CHECK(BinSearchBIN(fname, "Невідомий", 2, 5) == -1);
    CHECK(BinSearchBIN(fname, "Шевченко",  2, 4) == -1);

    std::remove(fname.c_str());
}
