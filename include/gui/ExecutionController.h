#pragma once

#include <condition_variable>
#include <mutex>
#include <atomic>

namespace sortviz {

class ExecutionController {
public:
    enum class Mode { Auto, Paused, Step };

    explicit ExecutionController(int delayMs = 150);

    void setMode(Mode mode);
    void setDelay(int ms);
    void requestStep();
    void waitForContinue();
    void stop();
    bool isStopped() const;

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    Mode mode_;
    bool stepRequested_;
    std::atomic<bool> stopped_;
    int delayMs_;
};

} // namespace sortviz
