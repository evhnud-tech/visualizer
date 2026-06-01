#include "sorts/MergeSort.h"

#include <vector>

namespace sortviz {

namespace {

void mergeSort(std::vector<int>& values, std::size_t left, std::size_t right, SortStats& stats, const ISortAlgorithm::StepCallback& onStep, std::vector<int>& buffer) {
    if (left >= right) {
        return;
    }

    const std::size_t middle = left + (right - left) / 2;
    ++stats.passes;
    mergeSort(values, left, middle, stats, onStep, buffer);
    mergeSort(values, middle + 1, right, stats, onStep, buffer);

    std::size_t i = left;
    std::size_t j = middle + 1;
    std::size_t k = left;

    while (i <= middle && j <= right) {
        ++stats.comparisons;
        if (values[i] <= values[j]) {
            buffer[k++] = values[i++];
        } else {
            buffer[k++] = values[j++];
        }
    }

    while (i <= middle) {
        buffer[k++] = values[i++];
    }

    while (j <= right) {
        buffer[k++] = values[j++];
    }

    for (std::size_t index = left; index <= right; ++index) {
        values[index] = buffer[index];
        if (onStep) {
            onStep(values, index, right, stats);
        }
    }
}

} // namespace

std::string MergeSort::name() const {
    return "MergeSort";
}

SortStats MergeSort::sort(std::vector<int>& values, const StepCallback& onStep) const {
    SortStats stats;
    if (values.empty()) {
        return stats;
    }

    std::vector<int> buffer(values.size());
    mergeSort(values, 0, values.size() - 1, stats, onStep, buffer);
    return stats;
}

} // namespace sortviz
