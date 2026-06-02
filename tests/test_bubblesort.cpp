#include <catch2/catch_test_macros.hpp>
// Быстрые проверки для разных входных данных 
#include <vector>
#include <algorithm>
#include "sorts/BubbleSort.h"

using namespace sortviz;

// Проверяю поведение на разных входных данных,
// включая пустой массив, одиночный элемент, уже отсортированный и с дубликатами
TEST_CASE("BubbleSort sorts various arrays correctly", "[BubbleSort]") {
    BubbleSort algo;

    struct Case { std::vector<int> input; std::vector<int> expected; };

    std::vector<Case> cases = {
        {{}, {}},
        {{1}, {1}},
        {{2,1}, {1,2}},
        {{3,1,2}, {1,2,3}},
        {{5,4,3,2,1}, {1,2,3,4,5}},
        {{1,2,2,1,3}, {1,1,2,2,3}}
    };

    for (const auto& c : cases) {
        // Копирую вход, запускаю сортировку и сравниваю с ожидаемым результатом
        auto v = c.input;
        SortStats stats = algo.sort(v, [&](const std::vector<int>&, std::size_t, std::size_t, const SortStats&){ /* ignore */ });
        REQUIRE(v == c.expected);
    }
}
