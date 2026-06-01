#include "sorts/BubbleSort.h"

namespace sortviz {

std::string BubbleSort::name() const {
    return "BubbleSort";
}

SortStats BubbleSort::sort(std::vector<int>& values, const StepCallback& onStep) const {
    SortStats stats;
    for (std::size_t pass = 0; pass < values.size(); ++pass) {
        bool swapped = false;
        ++stats.passes;
        for (std::size_t index = 0; index + 1 < values.size() - pass; ++index) {
            ++stats.comparisons;
            if (values[index] > values[index + 1]) {
                std::swap(values[index], values[index + 1]);
                ++stats.swaps;
                swapped = true;
                if (onStep) {
                    onStep(values, index, index + 1, stats);
                }
            }
        }
        if (!swapped) {
            break;
        }
    }
    return stats;
}

} // namespace sortviz
