#pragma once

#include "core/ISortAlgorithm.h"

namespace sortviz {

class InsertionSort final : public ISortAlgorithm {
public:
    std::string name() const override;
    SortStats sort(std::vector<int>& values, const StepCallback& onStep = StepCallback()) const override;
};

} // namespace sortviz
