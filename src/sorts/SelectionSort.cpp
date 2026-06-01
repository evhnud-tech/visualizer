#include "sorts/SelectionSort.h"

#include <utility>

namespace sortviz {

std::string SelectionSort::name() const {
    return "SelectionSort";
}

SortStats SelectionSort::sort(std::vector<int>& values, const StepCallback& onStep) const {
    SortStats stats;
    for (std::size_t start = 0; start < values.size(); ++start) {
        ++stats.passes;
        std::size_t minIndex = start;
        for (std::size_t index = start + 1; index < values.size(); ++index) {
            ++stats.comparisons;
            if (values[index] < values[minIndex]) {
                minIndex = index;
            }
        }
        if (minIndex != start) {
            std::swap(values[start], values[minIndex]);
            ++stats.swaps;
            if (onStep) {
                onStep(values, start, minIndex, stats);
            }
        }
    }
    return stats;
}

} // namespace sortviz
