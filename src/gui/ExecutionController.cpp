#include "gui/ExecutionController.h"

#include <chrono>

namespace sortviz {

ExecutionController::ExecutionController(int delayMs)
    : mode_(Mode::Auto), stepRequested_(false), stopped_(false), delayMs_(delayMs) {}

void ExecutionController::setMode(Mode mode) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        mode_ = mode;
    }
    cv_.notify_all();
}

void ExecutionController::setDelay(int ms) {
    std::lock_guard<std::mutex> lock(mutex_);
    delayMs_ = ms;
}

void ExecutionController::requestStep() {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        stepRequested_ = true;
    }
    cv_.notify_all();
}

void ExecutionController::waitForContinue() {
    std::unique_lock<std::mutex> lock(mutex_);
    if (stopped_) return;

    if (mode_ == Mode::Auto) {
        // wait for either stop or a short timeout (delay)
        cv_.wait_for(lock, std::chrono::milliseconds(delayMs_), [this] { return stopped_ || mode_ != Mode::Auto; });
        return;
    }

    if (mode_ == Mode::Paused) {
        cv_.wait(lock, [this] { return stopped_ || mode_ != Mode::Paused || stepRequested_; });
        if (stopped_) return;
    }

    if (mode_ == Mode::Step) {
        cv_.wait(lock, [this] { return stopped_ || stepRequested_; });
        stepRequested_ = false;
        // after a single step, switch back to Paused
        mode_ = Mode::Paused;
    }
}

void ExecutionController::stop() {
    stopped_ = true;
    cv_.notify_all();
}

bool ExecutionController::isStopped() const {
    return stopped_.load();
}

} // namespace sortviz
