#pragma once

#include "core/ISortAlgorithm.h"

#include <cstddef>
#include <string>
#include <vector>

namespace sortviz {

class StatsExporter {
public:
    static StatsExporter& getInstance();
    void clear();
    void recordSession(const std::string& algorithmName, const SortStats& stats, std::size_t elementCount, long long durationMs = 0);
    void exportToCSV(const std::string& filePath) const;

private:
    StatsExporter() = default;
    struct Session { std::string algorithm; SortStats stats; std::size_t elements; long long durationMs; };
    std::vector<Session> sessions_;
};

} // namespace sortviz
