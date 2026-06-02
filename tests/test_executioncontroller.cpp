#include <catch2/catch_test_macros.hpp>
// Проверяю поведение паузы, одиночного шага и остановки, используется поток
#include <thread>
#include <chrono>
#include "gui/ExecutionController.h"

using namespace sortviz;

// Проверяю основные сценарии: пауза, одиночный шаг и остановка
TEST_CASE("ExecutionController Paused and Step behavior", "[ExecutionController]") {
    ExecutionController ctrl(10);
    ctrl.setMode(ExecutionController::Mode::Paused);

    // Запускаю поток, который будет ждать разрешения продолжить
    bool proceeded = false;
    std::thread waiter([&]{
        ctrl.waitForContinue();
        proceeded = true;
    });

    // даю немного времени, чтобы поток точно заблокировался
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    REQUIRE(!proceeded);

    // делаю шаг - поток должен продолжить
    ctrl.requestStep();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    REQUIRE(proceeded);

    waiter.join();

    // проверяю стоп
    ctrl.stop();
    REQUIRE(ctrl.isStopped() == true);
}
