#include "core/Renderer.h"

#include <iostream>

namespace sortviz {

void Renderer::printArray(const std::vector<int>& values, std::size_t firstHighlight, std::size_t secondHighlight) const {
    for (std::size_t index = 0; index < values.size(); ++index) {
        if (index == firstHighlight || index == secondHighlight) {
            std::cout << '[' << values[index] << "] ";
        } else {
            std::cout << values[index] << ' ';
        }
    }
    std::cout << '\n';
}

} // namespace sortviz
