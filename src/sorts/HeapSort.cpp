#include "sorts/HeapSort.h"

#include <utility>

namespace sortviz {

namespace {

void heapify(std::vector<int>& values, std::size_t heapSize, std::size_t root, SortStats& stats, const ISortAlgorithm::StepCallback& onStep) {
    std::size_t largest = root;
    const std::size_t left = 2 * root + 1;
    const std::size_t right = 2 * root + 2;

    if (left < heapSize) {
        ++stats.comparisons;
        if (values[left] > values[largest]) {
            largest = left;
        }
    }

    if (right < heapSize) {
        ++stats.comparisons;
        if (values[right] > values[largest]) {
            largest = right;
        }
    }

    if (largest != root) {
        std::swap(values[root], values[largest]);
        ++stats.swaps;
        if (onStep) {
            onStep(values, root, largest, stats);
        }
        heapify(values, heapSize, largest, stats, onStep);
    }
}

} // namespace

std::string HeapSort::name() const {
    return "HeapSort";
}

SortStats HeapSort::sort(std::vector<int>& values, const StepCallback& onStep) const {
    SortStats stats;
    const std::size_t count = values.size();

    for (std::size_t index = count / 2; index > 0; --index) {
        heapify(values, count, index - 1, stats, onStep);
        ++stats.passes;
    }

    for (std::size_t index = count; index > 1; --index) {
        std::swap(values[0], values[index - 1]);
        ++stats.swaps;
        ++stats.passes;
        if (onStep) {
            onStep(values, 0, index - 1, stats);
        }
        heapify(values, index - 1, 0, stats, onStep);
    }

    return stats;
}

} // namespace sortviz
