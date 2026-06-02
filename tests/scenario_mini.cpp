#include <catch2/catch_test_macros.hpp>
// Мини-сценарий: сортировка + экспорт статистики
#include "sorts/BubbleSort.h"
#include "core/StatsExporter.h"
#include <fstream>

using namespace sortviz;

TEST_CASE("Scenario mini: sort and export", "[scenario]") {
    std::vector<int> v = {5,3,1,4,2};
    BubbleSort algo;
    SortStats stats = algo.sort(v);

    StatsExporter::getInstance().clear();
    StatsExporter::getInstance().recordSession(algo.name(), stats, v.size(), 0);
    StatsExporter::getInstance().exportToCSV("scenario_export.csv");

    REQUIRE(std::ifstream("scenario_export.csv").good());
    std::remove("scenario_export.csv");
}
