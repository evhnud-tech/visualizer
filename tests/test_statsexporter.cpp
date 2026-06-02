#include <catch2/catch_test_macros.hpp>
// Регистрирую несколько сессий и проверяю, что CSV создаётся с ожидаемым содержимым
#include <fstream>
#include <cstdio>
#include "core/StatsExporter.h"
#include "core/ISortAlgorithm.h"

using namespace sortviz;

// Для отладки: очищаю экспортер, регистрирую две сессии и проверяю, что CSV файл
// создается и содержит имена зарегистрированных алгоритмов.
TEST_CASE("StatsExporter records and exports CSV", "[StatsExporter]") {
    auto& exp = StatsExporter::getInstance();
    exp.clear();

    SortStats stats1; stats1.comparisons = 10; stats1.swaps = 5; stats1.passes = 3;
    exp.recordSession("AlgoA", stats1, 5, 123);

    SortStats stats2; stats2.comparisons = 7; stats2.swaps = 2; stats2.passes = 2;
    exp.recordSession("AlgoB", stats2, 3, 45);

    auto fname = std::string("test_stats_export_") + "tmp.csv";
    exp.exportToCSV(fname);

    // читаю созданный CSV и проверяю содержимое
    std::ifstream ifs(fname);
    REQUIRE(ifs.good());
    std::string content((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
    ifs.close();

    REQUIRE(content.find("AlgoA") != std::string::npos);
    REQUIRE(content.find("AlgoB") != std::string::npos);
    REQUIRE(!content.empty());

    // удаляю временный CSV
    std::remove(fname.c_str());
    exp.clear();
}
