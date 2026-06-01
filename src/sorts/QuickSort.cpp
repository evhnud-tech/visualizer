#include "sorts/QuickSort.h"

#include <utility>

namespace sortviz {

namespace {

std::size_t partition(std::vector<int>& values, std::size_t left, std::size_t right, SortStats& stats, const ISortAlgorithm::StepCallback& onStep) {
    const int pivot = values[right];
    std::size_t boundary = left;
    for (std::size_t index = left; index < right; ++index) {
        ++stats.comparisons;
        if (values[index] <= pivot) {
            if (boundary != index) {
                std::swap(values[boundary], values[index]);
                ++stats.swaps;
                if (onStep) {
                    onStep(values, boundary, index, stats);
                }
            }
            ++boundary;
        }
    }
    std::swap(values[boundary], values[right]);
    ++stats.swaps;
    if (onStep) {
        onStep(values, boundary, right, stats);
    }
    return boundary;
}

void quickSort(std::vector<int>& values, std::size_t left, std::size_t right, SortStats& stats, const ISortAlgorithm::StepCallback& onStep) {
    if (left >= right) {
        return;
    }
    ++stats.passes;
    const std::size_t pivotIndex = partition(values, left, right, stats, onStep);
    if (pivotIndex > 0) {
        quickSort(values, left, pivotIndex - 1, stats, onStep);
    }
    quickSort(values, pivotIndex + 1, right, stats, onStep);
}

} // namespace

std::string QuickSort::name() const {
    return "QuickSort";
}

SortStats QuickSort::sort(std::vector<int>& values, const StepCallback& onStep) const {
    SortStats stats;
    if (!values.empty()) {
        quickSort(values, 0, values.size() - 1, stats, onStep);
    }
    return stats;
}

} // namespace sortviz
