#include "sorts/InsertionSort.h"

namespace sortviz {

std::string InsertionSort::name() const {
    return "InsertionSort";
}

SortStats InsertionSort::sort(std::vector<int>& values, const StepCallback& onStep) const {
    SortStats stats;
    for (std::size_t index = 1; index < values.size(); ++index) {
        ++stats.passes;
        int key = values[index];
        std::size_t position = index;
        while (position > 0) {
            ++stats.comparisons;
            if (values[position - 1] <= key) {
                break;
            }
            values[position] = values[position - 1];
            --position;
            ++stats.swaps;
            if (onStep) {
                onStep(values, position, index, stats);
            }
        }
        values[position] = key;
        if (onStep) {
            onStep(values, position, index, stats);
        }
    }
    return stats;
}

} // namespace sortviz
