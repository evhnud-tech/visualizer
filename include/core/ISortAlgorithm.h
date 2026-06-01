#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

namespace sortviz {

struct SortStats {
    std::size_t comparisons = 0;
    std::size_t swaps = 0;
    std::size_t passes = 0;
};

class ISortAlgorithm {
public:
    using StepCallback = std::function<void(const std::vector<int>&, std::size_t, std::size_t, const SortStats&)>;

    virtual ~ISortAlgorithm() = default;

    virtual std::string name() const = 0;
    virtual SortStats sort(std::vector<int>& values, const StepCallback& onStep = StepCallback()) const = 0;
};

} // namespace sortviz
