#pragma once

#include "core/SortRegistry.h"

#include <string>
#include <vector>

namespace sortviz {

class SortVisualizer {
public:
    void run(const std::vector<std::string>& arguments = {});

private:
    SortRegistry registry_;

    static std::vector<int> generateSample();
    static std::vector<int> readManualArray();
    static int readInt(const char* prompt, int defaultValue);
    static bool readYesNo(const char* prompt, bool defaultValue);
};

} // namespace sortviz
