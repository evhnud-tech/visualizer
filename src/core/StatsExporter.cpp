#include "core/StatsExporter.h"

#include "core/ISortAlgorithm.h"

#include <fstream>
#include <stdexcept>

namespace sortviz {

StatsExporter& StatsExporter::getInstance() {
    static StatsExporter inst;
    return inst;
}

void StatsExporter::clear() {
    sessions_.clear();
}

void StatsExporter::recordSession(const std::string& algorithmName, const SortStats& stats, std::size_t elementCount, long long durationMs) {
    sessions_.push_back(Session{algorithmName, stats, elementCount, durationMs});
}

void StatsExporter::exportToCSV(const std::string& filePath) const {
    std::ofstream output(filePath, std::ios::trunc);
    if (!output.is_open()) {
        throw std::runtime_error("Cannot create CSV file: " + filePath);
    }
    output << "algorithm,elements,comparisons,swaps,passes,duration_ms\n";
    for (const auto& s : sessions_) {
        output << s.algorithm << ',' << s.elements << ',' << s.stats.comparisons << ',' << s.stats.swaps << ',' << s.stats.passes << ',' << s.durationMs << '\n';
    }
}

} // namespace sortviz
