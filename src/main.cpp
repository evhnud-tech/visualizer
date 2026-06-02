#include "core/SortVisualizer.h"

#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    std::vector<std::string> arguments;
    arguments.reserve(argc > 0 ? static_cast<std::size_t>(argc - 1) : 0U);
    for (int index = 1; index < argc; ++index) {
        arguments.emplace_back(argv[index]);
    }

    sortviz::SortVisualizer visualizer;
    visualizer.run(arguments);
    return 0;
}
