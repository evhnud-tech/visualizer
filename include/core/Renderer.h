#pragma once

#include <cstddef>
#include <vector>

namespace sortviz {

class Renderer {
public:
    void printArray(const std::vector<int>& values, std::size_t firstHighlight = static_cast<std::size_t>(-1), std::size_t secondHighlight = static_cast<std::size_t>(-1)) const;
};

} // namespace sortviz
