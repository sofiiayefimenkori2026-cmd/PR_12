// UnitTest_12_1_C.cpp
// Єфіменко Софія
// Модульний тест (doctest) для Лабораторної роботи № 12.1 (мова C)
// Варіант 8

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../PR_12.1_C/process.h"
#include <cstdio>

TEST_CASE("CannotBeSqrtValue_C: перевірка умови x < 0") {
    CHECK(CannotBeSqrtValue_C(-10.5) == true);
    CHECK(CannotBeSqrtValue_C(-0.001) == true);
    CHECK(CannotBeSqrtValue_C(0.0) == false);
    CHECK(CannotBeSqrtValue_C(4.0) == false);
}

TEST_CASE("ProcessBIN_C: відбір лише від'ємних компонент з бінарного файлу") {
    const char* src = "ut_12_1_c_src.dat";
    const char* dst = "ut_12_1_c_dst.dat";

    FILE* f = std::fopen(src, "wb");
    REQUIRE(f != nullptr);
    const double vals[] = {-3.5, 0.0, 2.25, -7.1, 16.0, -0.25};
    std::fwrite(vals, sizeof(double), 6, f);
    std::fclose(f);

    int copied = ProcessBIN_C(src, dst);
    CHECK(copied == 3);

    FILE* r = std::fopen(dst, "rb");
    REQUIRE(r != nullptr);
    double out[3] = {0.0, 0.0, 0.0};
    CHECK(std::fread(out, sizeof(double), 3, r) == 3);
    std::fclose(r);

    CHECK(out[0] == doctest::Approx(-3.5));
    CHECK(out[1] == doctest::Approx(-7.1));
    CHECK(out[2] == doctest::Approx(-0.25));

    std::remove(src);
    std::remove(dst);
}

TEST_CASE("ProcessBIN_C: файл без від'ємних компонент і неіснуючий файл") {
    const char* src = "ut_12_1_c_pos.dat";
    const char* dst = "ut_12_1_c_empty.dat";

    FILE* f = std::fopen(src, "wb");
    REQUIRE(f != nullptr);
    const double vals[] = {0.0, 1.0, 9.0};
    std::fwrite(vals, sizeof(double), 3, f);
    std::fclose(f);

    CHECK(ProcessBIN_C(src, dst) == 0);
    CHECK(ProcessBIN_C("nonexistent_12_1_c.dat", dst) == -1);

    std::remove(src);
    std::remove(dst);
}
