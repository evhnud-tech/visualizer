#include <catch2/catch_test_macros.hpp>
#include "core/SortRegistry.h"

using namespace sortviz;

TEST_CASE("SortRegistry contains known algorithms and find works", "[SortRegistry]") {
    SortRegistry reg;
    const auto& names = reg.names();

    REQUIRE(!names.empty());

    bool hasBubble = false;
    for (const auto& n : names) if (n == "BubbleSort") hasBubble = true;
    REQUIRE(hasBubble);

    const ISortAlgorithm* alg = reg.find("BubbleSort");
    REQUIRE(alg != nullptr);
    REQUIRE(alg->name() == std::string("BubbleSort"));

    const ISortAlgorithm* none = reg.find("NonExistingAlgoName");
    REQUIRE(none == nullptr);
}
