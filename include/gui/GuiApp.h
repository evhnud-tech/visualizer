#pragma once

#include "core/SortRegistry.h"
#include "gui/ExecutionController.h"

#include <SDL.h>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <memory>

namespace sortviz {

class GuiRenderer;

class GuiApp {
public:
    GuiApp();
    ~GuiApp();
    int run();

private:
    void startWorker(bool left, bool right);
    void stopWorker();
    void generateSample();

    SortRegistry registry_;
    std::vector<int> currentValues_;
    std::size_t firstHighlight_ = static_cast<std::size_t>(-1);
    std::size_t secondHighlight_ = static_cast<std::size_t>(-1);
    std::mutex dataMutex_;
    SortStats currentStats_;

    struct Runner {
        std::unique_ptr<ExecutionController> controller;
        std::thread thread;
        std::vector<int> values;
        std::size_t first = static_cast<std::size_t>(-1);
        std::size_t second = static_cast<std::size_t>(-1);
        SortStats stats;
        std::atomic<bool> running{false};
        std::string algorithm;
    };

    Runner leftRunner_;
    Runner rightRunner_;

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    GuiRenderer* guiRenderer_ = nullptr;

    std::atomic<bool> quitRequested_ = false;

    int delayMs_ = 100;
    int assignTarget_ = 0; // 0 = left, 1 = right
};

} // namespace sortviz
