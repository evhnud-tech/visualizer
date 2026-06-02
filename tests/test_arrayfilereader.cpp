#include <catch2/catch_test_macros.hpp>
// Создаю временные файлы с числами и проверяю корректное чтение
#include <fstream>
#include <cstdio>
#include "core/ArrayFileReader.h"

using namespace sortviz;

// Создаю временные файлы с пробел-разделенными числами и проверяю, что чтение корректно
TEST_CASE("ArrayFileReader reads arrays from files", "[ArrayFileReader]") {
    // Набор случаев: пустой, одиночный, последовательный, обратный, с дубликатами
    std::vector<std::vector<int>> cases = {
        {},
        {1},
        {1,2,3,4,5},
        {5,4,3,2,1},
        {1,1,2,2,3}
    };

    for (size_t i = 0; i < cases.size(); ++i) {
        auto fname = std::string("test_array_") + std::to_string(i) + ".txt";
        std::ofstream ofs(fname);
        for (size_t j = 0; j < cases[i].size(); ++j) {
            if (j) ofs << ' ';
            ofs << cases[i][j];
        }
        ofs << '\n';
        ofs.close();

        // читаем файл и сравниваем массивы
        auto read = ArrayFileReader::read(fname);
        REQUIRE(read == cases[i]);
        // удаляю временный файл
        std::remove(fname.c_str());
    }
}
