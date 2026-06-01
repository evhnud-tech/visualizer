#pragma once

#include "core/ISortAlgorithm.h"

#include <memory>
#include <string>
#include <vector>

namespace sortviz {

class SortRegistry {
public:
    SortRegistry();

    const std::vector<std::string>& names() const;
    const ISortAlgorithm* find(const std::string& name) const;

private:
    std::vector<std::unique_ptr<ISortAlgorithm>> algorithms_;
    std::vector<std::string> names_;
};

} // namespace sortviz
