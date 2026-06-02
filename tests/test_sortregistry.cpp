#include <catch2/catch_test_macros.hpp>
// Проверяю, что все алгоритмы зарегистрированы и поиск по имени работает
#include "core/SortRegistry.h"

using namespace sortviz;

// Проверяю, что реестр правильно инициализируется
// и что поиск по имени возвращает корректный указатель на алгоритм
TEST_CASE("SortRegistry contains known algorithms and find works", "[SortRegistry]") {
    SortRegistry reg;
    const auto& names = reg.names();

    // ожидаю, что реестр не пуст
    REQUIRE(!names.empty());

    // проверка наличия конкретного алгоритма
    bool hasBubble = false;
    for (const auto& n : names) if (n == "BubbleSort") hasBubble = true;
    REQUIRE(hasBubble);

    // проверка поиска
    const ISortAlgorithm* alg = reg.find("BubbleSort");
    REQUIRE(alg != nullptr);
    REQUIRE(alg->name() == std::string("BubbleSort"));

    // несуществующее имя -> nullptr
    const ISortAlgorithm* none = reg.find("NonExistingAlgoName");
    REQUIRE(none == nullptr);
}
