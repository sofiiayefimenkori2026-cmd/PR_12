// UnitTest_12_1_CPP.cpp
// Єфіменко Софія
// Модульний тест (doctest) для Лабораторної роботи № 12.1 (мова C++)
// Варіант 8

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../PR_12.1_CPP/process.h"
#include <cstdio>
#include <fstream>

TEST_CASE("CannotBeSqrtValue_CPP: перевірка умови x < 0") {
    CHECK(CannotBeSqrtValue_CPP(-12.4) == true);
    CHECK(CannotBeSqrtValue_CPP(-0.01) == true);
    CHECK(CannotBeSqrtValue_CPP(0.0) == false);
    CHECK(CannotBeSqrtValue_CPP(9.25) == false);
}

TEST_CASE("ProcessBIN_CPP: відбір від'ємних компонент у новий бінарний файл") {
    const std::string src = "ut_12_1_cpp_src.dat";
    const std::string dst = "ut_12_1_cpp_dst.dat";

    {
        std::ofstream fout(src, std::ios::binary);
        REQUIRE(fout.is_open());
        const double vals[] = {-4.5, 0.0, 5.5, -1.25, -8.0, 3.0};
        for (double v : vals) {
            fout.write(reinterpret_cast<const char*>(&v), sizeof(double));
        }
    }

    int copied = ProcessBIN_CPP(src, dst);
    CHECK(copied == 3);

    std::ifstream fin(dst, std::ios::binary);
    REQUIRE(fin.is_open());
    double x = 0.0;
    REQUIRE(static_cast<bool>(fin.read(reinterpret_cast<char*>(&x), sizeof(double))));
    CHECK(x == doctest::Approx(-4.5));
    REQUIRE(static_cast<bool>(fin.read(reinterpret_cast<char*>(&x), sizeof(double))));
    CHECK(x == doctest::Approx(-1.25));
    REQUIRE(static_cast<bool>(fin.read(reinterpret_cast<char*>(&x), sizeof(double))));
    CHECK(x == doctest::Approx(-8.0));
    fin.close();

    std::remove(src.c_str());
    std::remove(dst.c_str());
}

TEST_CASE("ProcessBIN_CPP: файл без від'ємних чисел та неіснуючий файл") {
    const std::string src = "ut_12_1_cpp_pos.dat";
    const std::string dst = "ut_12_1_cpp_empty.dat";

    {
        std::ofstream fout(src, std::ios::binary);
        const double vals[] = {0.0, 2.5, 16.0};
        for (double v : vals) {
            fout.write(reinterpret_cast<const char*>(&v), sizeof(double));
        }
    }

    CHECK(ProcessBIN_CPP(src, dst) == 0);
    CHECK(ProcessBIN_CPP("nonexistent_12_1_cpp.dat", dst) == -1);

    std::remove(src.c_str());
    std::remove(dst.c_str());
}
