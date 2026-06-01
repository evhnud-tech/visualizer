#include "core/SortVisualizer.h"

#include "core/ArrayFileReader.h"
#include "core/ISortAlgorithm.h"
#include "core/Renderer.h"
#include "core/StatsExporter.h"

#include <chrono>
#include <cctype>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <thread>

namespace sortviz {

namespace {

void printHeader(const std::string& text) {
    std::cout << "\n=== " << text << " ===\n";
}

} // namespace

std::vector<int> SortVisualizer::generateSample() {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> distribution(1, 99);

    std::vector<int> values;
    values.reserve(10);
    for (int i = 0; i < 10; ++i) {
        values.push_back(distribution(generator));
    }
    return values;
}

std::vector<int> SortVisualizer::readManualArray() {
    std::cout << "Enter numbers separated by spaces: ";
    std::string line;
    std::getline(std::cin >> std::ws, line);

    std::istringstream stream(line);
    std::vector<int> values;
    int value = 0;
    while (stream >> value) {
        values.push_back(value);
    }
    return values;
}

int SortVisualizer::readInt(const char* prompt, int defaultValue) {
    std::cout << prompt << " [" << defaultValue << "]: ";
    std::string line;
    std::getline(std::cin >> std::ws, line);
    if (line.empty()) {
        return defaultValue;
    }

    try {
        return std::stoi(line);
    } catch (...) {
        return defaultValue;
    }
}

bool SortVisualizer::readYesNo(const char* prompt, bool defaultValue) {
    std::cout << prompt << (defaultValue ? " [Y/n]: " : " [y/N]: ");
    std::string line;
    std::getline(std::cin >> std::ws, line);
    if (line.empty()) {
        return defaultValue;
    }

    const char answer = static_cast<char>(std::tolower(static_cast<unsigned char>(line.front())));
    return answer == 'y';
}

void SortVisualizer::run() {
    printHeader("Sort Visualizer");

    std::cout << "1) sample array\n";
    std::cout << "2) enter array manually\n";
    std::cout << "3) load array from file\n";
    const int inputMode = readInt("Choose input mode", 1);

    std::vector<int> baseValues;
    try {
        if (inputMode == 2) {
            baseValues = readManualArray();
        } else if (inputMode == 3) {
            std::cout << "File path: ";
            std::string filePath;
            std::getline(std::cin >> std::ws, filePath);
            baseValues = ArrayFileReader::read(filePath);
        } else {
            baseValues = generateSample();
        }
    } catch (const std::exception& error) {
        std::cerr << "Input error: " << error.what() << '\n';
        std::cout << "Falling back to sample array.\n";
        baseValues = generateSample();
    }

    if (baseValues.empty()) {
        baseValues = generateSample();
    }

    std::cout << "Array size: " << baseValues.size() << '\n';
    Renderer renderer;
    renderer.printArray(baseValues);

    const bool runAll = readYesNo("Run all algorithms one by one?", true);
    const int delayMs = readInt("Delay between steps in milliseconds", 150);

    std::vector<std::string> algorithmNames;
    if (runAll) {
        algorithmNames = registry_.names();
    } else {
        std::cout << "Available algorithms:\n";
        const auto& names = registry_.names();
        for (std::size_t index = 0; index < names.size(); ++index) {
            std::cout << index + 1 << ") " << names[index] << '\n';
        }
        const int algorithmIndex = readInt("Choose algorithm", 1);
        if (algorithmIndex >= 1 && static_cast<std::size_t>(algorithmIndex) <= names.size()) {
            algorithmNames.push_back(names[static_cast<std::size_t>(algorithmIndex - 1)]);
        } else {
            algorithmNames.push_back(names.front());
        }
    }

    for (const auto& algorithmName : algorithmNames) {
        const ISortAlgorithm* algorithm = registry_.find(algorithmName);
        if (!algorithm) {
            continue;
        }

        std::vector<int> values = baseValues;
        printHeader(algorithm->name());

        auto onStep = [&](const std::vector<int>& current, std::size_t first, std::size_t second, const SortStats& /*stats*/) {
            renderer.printArray(current, first, second);
            if (delayMs > 0) {
                std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
            }
        };

        const auto start = std::chrono::steady_clock::now();
        SortStats stats = algorithm->sort(values, onStep);
        const auto finish = std::chrono::steady_clock::now();
        const auto durationMs = std::chrono::duration_cast<std::chrono::milliseconds>(finish - start).count();

        std::cout << "Sorted result: ";
        renderer.printArray(values);
        std::cout << "Comparisons: " << stats.comparisons << '\n';
        std::cout << "Swaps: " << stats.swaps << '\n';
        std::cout << "Passes: " << stats.passes << '\n';
        std::cout << "Duration (ms): " << durationMs << '\n';

        if (readYesNo("Export statistics to CSV?", false)) {
            const std::string fileName = algorithm->name() + "_stats.csv";
            StatsExporter::getInstance().clear();
            StatsExporter::getInstance().recordSession(algorithm->name(), stats, values.size(), durationMs);
            StatsExporter::getInstance().exportToCSV(fileName);
            StatsExporter::getInstance().clear();
            std::cout << "Saved to " << fileName << '\n';
        }
    }
}

} // namespace sortviz
