#pragma once

#include <string>
#include <vector>

namespace sortviz {

class ArrayFileReader {
public:
    static std::vector<int> read(const std::string& filePath);
};

} // namespace sortviz
