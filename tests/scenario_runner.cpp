#include "sorts/BubbleSort.h"
#include "core/StatsExporter.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace sortviz;

// Отдельный сценарий для проверки проекта целиком
// запускаю сортировку, собираю статистику и сохраняю CSV
int main(int argc, char* argv[]) {
    // По умолчанию сохраняю отчет сюда, если аргумент не передали.
    std::string exportFile = "scenario_export.csv";
    if (argc > 1 && std::string(argv[1]) == "--export" && argc > 2) {
        exportFile = argv[2];
    }

    // Беру маленький набор чисел, чтобы сценарий был быстрым и наглядным.
    std::vector<int> values = {5, 3, 1, 4, 2};
    BubbleSort algorithm;

    // Засекаю время сортировки, чтобы потом положить его в статистику.
    const auto start = std::chrono::steady_clock::now();
    SortStats stats = algorithm.sort(values);
    const auto finish = std::chrono::steady_clock::now();
    const auto durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(finish - start).count();

    // Очищаю прошлые записи, чтобы в CSV попал только этот сценарий.
    StatsExporter::getInstance().clear();
    StatsExporter::getInstance().recordSession(algorithm.name(), stats, values.size(), durationMs);
    StatsExporter::getInstance().exportToCSV(exportFile);
    StatsExporter::getInstance().clear();

    // Печатаю итог, чтобы было видно, что сценарий реально отработал.
    std::cout << "Scenario finished: ";
    for (std::size_t index = 0; index < values.size(); ++index) {
        if (index > 0) {
            std::cout << ' ';
        }
        std::cout << values[index];
    }
    std::cout << "\nSaved stats to " << exportFile << '\n';

    return 0;
}
