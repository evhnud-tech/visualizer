#include "core/SortRegistry.h"

#include "core/ISortAlgorithm.h"
#include "sorts/BubbleSort.h"
#include "sorts/HeapSort.h"
#include "sorts/InsertionSort.h"
#include "sorts/MergeSort.h"
#include "sorts/QuickSort.h"
#include "sorts/SelectionSort.h"

#include <algorithm>

namespace sortviz {

namespace {

template <typename T>
void addAlgorithm(std::vector<std::unique_ptr<ISortAlgorithm>>& algorithms, std::vector<std::string>& names) {
    algorithms.push_back(std::make_unique<T>());
    names.push_back(algorithms.back()->name());
}

} // namespace

SortRegistry::SortRegistry() {
    addAlgorithm<BubbleSort>(algorithms_, names_);
    addAlgorithm<SelectionSort>(algorithms_, names_);
    addAlgorithm<InsertionSort>(algorithms_, names_);
    addAlgorithm<QuickSort>(algorithms_, names_);
    addAlgorithm<MergeSort>(algorithms_, names_);
    addAlgorithm<HeapSort>(algorithms_, names_);
}

const std::vector<std::string>& SortRegistry::names() const {
    return names_;
}

const ISortAlgorithm* SortRegistry::find(const std::string& name) const {
    auto it = std::find_if(algorithms_.begin(), algorithms_.end(), [&](const auto& algorithm) {
        return algorithm->name() == name;
    });

    if (it == algorithms_.end()) {
        return nullptr;
    }

    return it->get();
}

} // namespace sortviz
