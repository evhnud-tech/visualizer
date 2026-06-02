#include "core/SortVisualizer.h"

#include "core/ArrayFileReader.h"
#include "core/ISortAlgorithm.h"
#include "core/Renderer.h"
#include "core/StatsExporter.h"

#include <chrono>
#include <algorithm>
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

struct CommandLineOptions {
    bool help = false;
    bool allAlgorithms = false;
    bool exportCsv = false;
    bool hasAlgorithm = false;
    bool hasInputFile = false;
    int delayMs = 150;
    std::string algorithmName;
    std::string inputFile;
    std::string exportFile;
};

CommandLineOptions parseArguments(const std::vector<std::string>& arguments) {
    CommandLineOptions options;

    for (std::size_t index = 0; index < arguments.size(); ++index) {
        const std::string& argument = arguments[index];

        if (argument == "--help" || argument == "-h") {
            options.help = true;
        } else if (argument == "--all") {
            options.allAlgorithms = true;
        } else if (argument == "--algorithm" && index + 1 < arguments.size()) {
            options.algorithmName = arguments[++index];
            options.hasAlgorithm = true;
        } else if (argument.rfind("--algorithm=", 0) == 0) {
            options.algorithmName = argument.substr(std::string("--algorithm=").size());
            options.hasAlgorithm = true;
        } else if (argument == "--file" && index + 1 < arguments.size()) {
            options.inputFile = arguments[++index];
            options.hasInputFile = true;
        } else if (argument.rfind("--file=", 0) == 0) {
            options.inputFile = argument.substr(std::string("--file=").size());
            options.hasInputFile = true;
        } else if (argument == "--export" && index + 1 < arguments.size()) {
            options.exportFile = arguments[++index];
            options.exportCsv = true;
        } else if (argument.rfind("--export=", 0) == 0) {
            options.exportFile = argument.substr(std::string("--export=").size());
            options.exportCsv = true;
        } else if (argument == "--delay" && index + 1 < arguments.size()) {
            options.delayMs = std::max(0, std::stoi(arguments[++index]));
        } else if (argument.rfind("--delay=", 0) == 0) {
            options.delayMs = std::max(0, std::stoi(argument.substr(std::string("--delay=").size())));
        }
    }

    return options;
}

void printUsage() {
    std::cout << "Usage:\n"
              << "  target_exec [--all] [--algorithm NAME] [--file PATH] [--delay MS] [--export FILE] [--help]\n\n"
              << "Examples:\n"
              << "  target_exec --algorithm BubbleSort --delay 0\n"
              << "  target_exec --all --export report.csv\n"
              << "  target_exec --file data.txt --algorithm QuickSort\n";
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

void SortVisualizer::run(const std::vector<std::string>& arguments) {
    printHeader("Sort Visualizer");

    const CommandLineOptions options = parseArguments(arguments);
    if (options.help) {
        printUsage();
        return;
    }

    const bool nonInteractive = !arguments.empty();

    auto loadBaseValues = [&]() {
        if (options.hasInputFile) {
            return ArrayFileReader::read(options.inputFile);
        }
        return generateSample();
    };

    auto runAlgorithms = [&](const std::vector<std::string>& algorithmNames, const std::vector<int>& baseValues) {
        Renderer renderer;
        renderer.printArray(baseValues);

        for (const auto& algorithmName : algorithmNames) {
            const ISortAlgorithm* algorithm = registry_.find(algorithmName);
            if (!algorithm) {
                std::cerr << "Unknown algorithm: " << algorithmName << '\n';
                continue;
            }

            std::vector<int> values = baseValues;
            printHeader(algorithm->name());

            auto onStep = [&](const std::vector<int>& current, std::size_t first, std::size_t second, const SortStats& /*stats*/) {
                renderer.printArray(current, first, second);
                if (options.delayMs > 0) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(options.delayMs));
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

            if (options.exportCsv) {
                StatsExporter::getInstance().clear();
                StatsExporter::getInstance().recordSession(algorithm->name(), stats, values.size(), durationMs);
                StatsExporter::getInstance().exportToCSV(options.exportFile);
                StatsExporter::getInstance().clear();
                std::cout << "Saved to " << options.exportFile << '\n';
            }
        }
    };

    if (nonInteractive) {
        std::vector<int> baseValues;
        try {
            baseValues = loadBaseValues();
        } catch (const std::exception& error) {
            std::cerr << "Input error: " << error.what() << '\n';
            baseValues = generateSample();
        }

        if (baseValues.empty()) {
            baseValues = generateSample();
        }

        std::vector<std::string> algorithmNames;
        if (options.allAlgorithms) {
            algorithmNames = registry_.names();
        } else if (options.hasAlgorithm) {
            algorithmNames.push_back(options.algorithmName);
        } else {
            algorithmNames.push_back(registry_.names().front());
        }

        std::cout << "Array size: " << baseValues.size() << '\n';
        runAlgorithms(algorithmNames, baseValues);
        return;
    }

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

    runAlgorithms(algorithmNames, baseValues);
}

} // namespace sortviz
