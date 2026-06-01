#include <catch2/catch_test_macros.hpp>
#include <thread>
#include <chrono>
#include "gui/ExecutionController.h"

using namespace sortviz;

TEST_CASE("ExecutionController Paused and Step behavior", "[ExecutionController]") {
    ExecutionController ctrl(10);
    ctrl.setMode(ExecutionController::Mode::Paused);

    bool proceeded = false;
    std::thread waiter([&]{
        ctrl.waitForContinue();
        proceeded = true;
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    REQUIRE(!proceeded);

    ctrl.requestStep();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    REQUIRE(proceeded);

    waiter.join();

    ctrl.stop();
    REQUIRE(ctrl.isStopped() == true);
}
