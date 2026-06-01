#include "core/ArrayFileReader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace sortviz {

std::vector<int> ArrayFileReader::read(const std::string& filePath) {
    std::ifstream input(filePath);
    if (!input.is_open()) {
        throw std::runtime_error("Cannot open file: " + filePath);
    }

    std::vector<int> values;
    std::string token;
    while (std::getline(input, token, ',')) {
        std::istringstream stream(token);
        int value = 0;
        while (stream >> value) {
            values.push_back(value);
        }
    }

    if (values.empty()) {
        input.clear();
        input.seekg(0);
        int value = 0;
        while (input >> value) {
            values.push_back(value);
        }
    }

    return values;
}

} // namespace sortviz
