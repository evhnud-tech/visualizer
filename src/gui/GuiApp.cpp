#include "gui/GuiApp.h"
#include "gui/GuiRenderer.h"
#include "core/SortRegistry.h"
#include "core/ISortAlgorithm.h"
#include "core/StatsExporter.h"

#include <SDL.h>
#include <SDL_ttf.h>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <random>
#include <stdexcept>

namespace sortviz {

GuiApp::GuiApp() {
    generateSample();
}

GuiApp::~GuiApp() {
    stopWorker();
    if (guiRenderer_) delete guiRenderer_;
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    SDL_Quit();
}

void GuiApp::generateSample() {
    std::mt19937 gen(static_cast<unsigned int>(std::chrono::system_clock::now().time_since_epoch().count()));
    std::uniform_int_distribution<int> dist(1, 100);
    std::vector<int> v(30);
    for (auto &x : v) x = dist(gen);
    std::lock_guard<std::mutex> lk(dataMutex_);
    currentValues_ = v;
    firstHighlight_ = static_cast<std::size_t>(-1);
    secondHighlight_ = static_cast<std::size_t>(-1);
}

void GuiApp::startWorker(bool left, bool right) {
    auto startRunner = [this](Runner& r) {
        if (r.running) return;
        r.controller = std::make_unique<ExecutionController>(delayMs_);
        std::string algorithmName;
        {
            std::lock_guard<std::mutex> lk(dataMutex_);
            if (r.values.empty() || r.values.size() != currentValues_.size()) {
                r.values = currentValues_;
                r.first = static_cast<std::size_t>(-1);
                r.second = static_cast<std::size_t>(-1);
                r.stats = SortStats();
            }
            algorithmName = r.algorithm.empty() ? registry_.names().front() : r.algorithm;
        }
        r.running = true;
        r.thread = std::thread([this, &r, algorithmName]() {
            const ISortAlgorithm* algorithm = registry_.find(algorithmName);
            if (!algorithm) {
                r.running = false;
                return;
            }

            auto onStep = [this, &r](const std::vector<int>& current, std::size_t a, std::size_t b, const SortStats& stats) {
                {
                    std::lock_guard<std::mutex> guard(dataMutex_);
                    r.values = current;
                    r.first = a;
                    r.second = b;
                    r.stats = stats;
                }
                r.controller->waitForContinue();
                if (r.controller->isStopped()) {
                    throw std::runtime_error("sort cancelled");
                }
            };

            try {
                algorithm->sort(r.values, onStep);
            } catch (...) {
            }

            r.running = false;
        });
    };

    if (left) {
        startRunner(leftRunner_);
    }
    if (right) {
        startRunner(rightRunner_);
    }
}

void GuiApp::stopWorker() {
    auto stopRunner = [](Runner& r) {
        if (r.controller) r.controller->stop();
        if (r.thread.joinable()) r.thread.join();
        r.running = false;
    };

    stopRunner(leftRunner_);
    stopRunner(rightRunner_);
}

int GuiApp::run() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    window_ = SDL_CreateWindow("Sort Visualizer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 480, SDL_WINDOW_SHOWN);
    if (!window_) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window_);
        SDL_Quit();
        return 1;
    }

    guiRenderer_ = new GuiRenderer(renderer_, 800, 480);

    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init failed: " << TTF_GetError() << std::endl;
    }

    const char* fontPath = "C:/Windows/Fonts/arial.ttf";
    TTF_Font* font = nullptr;
    font = TTF_OpenFont(fontPath, 14);
    if (!font) {
        std::cerr << "Failed to load font at " << fontPath << ": " << TTF_GetError() << std::endl;
    }

    // UI layout: left control panel width and two viewports for comparison
    const int panelW = 250;
    const int topBarH = 48;
    const int footerH = 116;
    const int viewportY = topBarH + 8;
    const int viewportH = 300;
    SDL_Rect leftViewport{panelW, viewportY, (800 - panelW) / 2, viewportH};
    SDL_Rect rightViewport{panelW + (800 - panelW) / 2, viewportY, (800 - panelW) / 2, viewportH};

    struct Button { SDL_Rect rect; const char* label; };
    std::vector<Button> buttons = {
        {{12, 56, 106, 28}, "Start Left"},
        {{132, 56, 106, 28}, "Start Right"},
        {{12, 90, 106, 28}, "Start Both"},
        {{132, 90, 106, 28}, "Stop Both"},
        {{12, 124, 106, 28}, "Generate"},
        {{132, 124, 106, 28}, "Export CSV"}
    };

    const auto& algNames = registry_.names();

    struct TextTexture {
        SDL_Texture* texture = nullptr;
        SDL_Rect rect{0, 0, 0, 0};
    };

    auto createTextTexture = [&](const char* text, SDL_Color color) -> TextTexture {
        TextTexture out;
        if (!font) {
            return out;
        }
        SDL_Surface* surf = TTF_RenderUTF8_Blended(font, text, color);
        if (!surf) {
            return out;
        }
        out.texture = SDL_CreateTextureFromSurface(renderer_, surf);
        if (out.texture) {
            SDL_QueryTexture(out.texture, nullptr, nullptr, &out.rect.w, &out.rect.h);
        }
        SDL_FreeSurface(surf);
        return out;
    };

    std::vector<TextTexture> buttonLabels;
    buttonLabels.reserve(buttons.size());
    for (const auto& button : buttons) {
        TextTexture label = createTextTexture(button.label, SDL_Color{18, 22, 33, 255});
        if (label.texture) {
            label.rect.x = button.rect.x + (button.rect.w - label.rect.w) / 2;
            label.rect.y = button.rect.y + (button.rect.h - label.rect.h) / 2;
        }
        buttonLabels.push_back(label);
    }

    const SDL_Rect leftAssign{12, 164, 52, 22};
    const SDL_Rect rightAssign{70, 164, 52, 22};
    TextTexture leftAssignLabel = createTextTexture("Left", SDL_Color{255, 255, 255, 255});
    TextTexture rightAssignLabel = createTextTexture("Right", SDL_Color{255, 255, 255, 255});
    if (leftAssignLabel.texture) {
        leftAssignLabel.rect.x = leftAssign.x + (leftAssign.w - leftAssignLabel.rect.w) / 2;
        leftAssignLabel.rect.y = leftAssign.y + (leftAssign.h - leftAssignLabel.rect.h) / 2;
    }
    if (rightAssignLabel.texture) {
        rightAssignLabel.rect.x = rightAssign.x + (rightAssign.w - rightAssignLabel.rect.w) / 2;
        rightAssignLabel.rect.y = rightAssign.y + (rightAssign.h - rightAssignLabel.rect.h) / 2;
    }

    std::vector<TextTexture> algorithmLabels;
    algorithmLabels.reserve(algNames.size());
    for (std::size_t i = 0; i < algNames.size(); ++i) {
        TextTexture label = createTextTexture(algNames[i].c_str(), SDL_Color{20, 24, 34, 255});
        if (label.texture) {
            label.rect.x = 12 + 10;
            label.rect.y = 238 + static_cast<int>(i) * 22 + 4;
        }
        algorithmLabels.push_back(label);
    }

    TextTexture titleLabel = createTextTexture("Sort Visualizer", SDL_Color{255, 255, 255, 255});
    if (titleLabel.texture) {
        titleLabel.rect.x = 280;
        titleLabel.rect.y = 12;
    }

    std::string statusMessage = "Ready";

    bool localQuit = false;
    while (!localQuit && !quitRequested_) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                localQuit = true;
                quitRequested_ = true;
            } else if (ev.type == SDL_MOUSEBUTTONDOWN) {
                int mx = ev.button.x;
                int my = ev.button.y;
                // buttons handling
                for (std::size_t i = 0; i < buttons.size(); ++i) {
                    const SDL_Rect& r = buttons[i].rect;
                    if (mx >= r.x && mx <= r.x + r.w && my >= r.y && my <= r.y + r.h) {
                        const std::string label = buttons[i].label;
                        if (label == "Start Left") {
                            if (leftRunner_.algorithm.empty() && !algNames.empty()) leftRunner_.algorithm = algNames.front();
                            startWorker(true, false);
                        } else if (label == "Start Right") {
                            if (rightRunner_.algorithm.empty() && !algNames.empty()) rightRunner_.algorithm = algNames.front();
                            startWorker(false, true);
                        } else if (label == "Start Both") {
                            if (leftRunner_.algorithm.empty() && !algNames.empty()) leftRunner_.algorithm = algNames.front();
                            if (rightRunner_.algorithm.empty() && !algNames.empty()) rightRunner_.algorithm = algNames.front();
                            startWorker(true, true);
                        } else if (label == "Stop Both") {
                            stopWorker();
                        } else if (label == "Generate") {
                            stopWorker();
                            generateSample();
                            {
                                std::lock_guard<std::mutex> lk(dataMutex_);
                                leftRunner_.values = currentValues_;
                                leftRunner_.first = static_cast<std::size_t>(-1);
                                leftRunner_.second = static_cast<std::size_t>(-1);
                                leftRunner_.stats = SortStats();
                                rightRunner_.values = currentValues_;
                                rightRunner_.first = static_cast<std::size_t>(-1);
                                rightRunner_.second = static_cast<std::size_t>(-1);
                                rightRunner_.stats = SortStats();
                            }
                            statusMessage = "Generated new array";
                        } else if (label == "Export CSV") {
                            try {
                                const auto exportPath = std::filesystem::current_path() / "sessions_export.csv";
                                std::lock_guard<std::mutex> lk(dataMutex_);
                                StatsExporter::getInstance().clear();
                                if (!leftRunner_.algorithm.empty()) {
                                    StatsExporter::getInstance().recordSession(leftRunner_.algorithm, leftRunner_.stats, leftRunner_.values.size());
                                }
                                if (!rightRunner_.algorithm.empty()) {
                                    StatsExporter::getInstance().recordSession(rightRunner_.algorithm, rightRunner_.stats, rightRunner_.values.size());
                                }
                                StatsExporter::getInstance().exportToCSV(exportPath.string());
                                StatsExporter::getInstance().clear();
                                statusMessage = "Exported to " + exportPath.string();
                            } catch (const std::exception& ex) {
                                std::cerr << "Export failed: " << ex.what() << std::endl;
                                statusMessage = std::string("Export failed: ") + ex.what();
                            }
                        }
                    }
                }

                // assign target toggles (two small boxes)
                if (mx >= leftAssign.x && mx <= leftAssign.x + leftAssign.w && my >= leftAssign.y && my <= leftAssign.y + leftAssign.h) {
                    assignTarget_ = 0;
                }
                if (mx >= rightAssign.x && mx <= rightAssign.x + rightAssign.w && my >= rightAssign.y && my <= rightAssign.y + rightAssign.h) {
                    assignTarget_ = 1;
                }

                // algorithm clicks (list at left)
                for (std::size_t i = 0; i < algNames.size(); ++i) {
                    SDL_Rect ar{12, 238 + static_cast<int>(i) * 22, 216, 20};
                    if (mx >= ar.x && mx <= ar.x + ar.w && my >= ar.y && my <= ar.y + ar.h) {
                        std::lock_guard<std::mutex> lk(dataMutex_);
                        if (assignTarget_ == 0) leftRunner_.algorithm = algNames[i];
                        else rightRunner_.algorithm = algNames[i];
                    }
                }
            } else if (ev.type == SDL_KEYDOWN) {
                const SDL_Keycode k = ev.key.keysym.sym;
                if (k == SDLK_ESCAPE) {
                    localQuit = true;
                    quitRequested_ = true;
                }
            }
        }

        // render background
        SDL_SetRenderDrawColor(renderer_, 40, 40, 40, 255);
        SDL_RenderClear(renderer_);

        // render left and right viewports
        {
            struct RunnerSnapshot { std::vector<int> values; std::size_t first; std::size_t second; SortStats stats; bool running; std::string algorithm; };
            RunnerSnapshot leftCopy, rightCopy;
            {
                std::lock_guard<std::mutex> lk(dataMutex_);
                leftCopy.values = leftRunner_.values;
                leftCopy.first = leftRunner_.first;
                leftCopy.second = leftRunner_.second;
                leftCopy.stats = leftRunner_.stats;
                leftCopy.running = leftRunner_.running.load();
                leftCopy.algorithm = leftRunner_.algorithm;

                rightCopy.values = rightRunner_.values;
                rightCopy.first = rightRunner_.first;
                rightCopy.second = rightRunner_.second;
                rightCopy.stats = rightRunner_.stats;
                rightCopy.running = rightRunner_.running.load();
                rightCopy.algorithm = rightRunner_.algorithm;
            }
            guiRenderer_->render(leftViewport, leftCopy.values, leftCopy.first, leftCopy.second);
            guiRenderer_->render(rightViewport, rightCopy.values, rightCopy.first, rightCopy.second);
        }

        // draw UI overlay: buttons, assign toggles, algorithm list and stats
        SDL_Rect sidebar{0, 0, panelW, 480};
        SDL_SetRenderDrawColor(renderer_, 18, 24, 38, 255);
        SDL_RenderFillRect(renderer_, &sidebar);
        SDL_SetRenderDrawColor(renderer_, 58, 74, 102, 255);
        SDL_RenderDrawLine(renderer_, panelW, 0, panelW, 480);

        SDL_Rect topStrip{0, 0, 800, topBarH};
        SDL_SetRenderDrawColor(renderer_, 28, 34, 50, 255);
        SDL_RenderFillRect(renderer_, &topStrip);
        SDL_SetRenderDrawColor(renderer_, 70, 94, 138, 255);
        SDL_RenderDrawLine(renderer_, 0, topBarH, 800, topBarH);

        for (std::size_t i = 0; i < buttons.size(); ++i) {
            const auto& btn = buttons[i];
            SDL_SetRenderDrawColor(renderer_, 230, 235, 242, 255);
            SDL_RenderFillRect(renderer_, &btn.rect);
            SDL_SetRenderDrawColor(renderer_, 120, 132, 148, 255);
            SDL_RenderDrawRect(renderer_, &btn.rect);
            if (buttonLabels[i].texture) {
                SDL_RenderCopy(renderer_, buttonLabels[i].texture, nullptr, &buttonLabels[i].rect);
            }
        }

        SDL_SetRenderDrawColor(renderer_, 84, 106, 156, 255);
        SDL_RenderFillRect(renderer_, &leftAssign);
        SDL_SetRenderDrawColor(renderer_, 120, 140, 188, 255);
        SDL_RenderFillRect(renderer_, &rightAssign);
        if (assignTarget_ == 0) {
            SDL_SetRenderDrawColor(renderer_, 255, 208, 92, 255);
            SDL_RenderDrawRect(renderer_, &leftAssign);
        } else {
            SDL_SetRenderDrawColor(renderer_, 255, 208, 92, 255);
            SDL_RenderDrawRect(renderer_, &rightAssign);
        }
        if (leftAssignLabel.texture) {
            SDL_RenderCopy(renderer_, leftAssignLabel.texture, nullptr, &leftAssignLabel.rect);
        }
        if (rightAssignLabel.texture) {
            SDL_RenderCopy(renderer_, rightAssignLabel.texture, nullptr, &rightAssignLabel.rect);
        }

        SDL_Rect listHeader{12, 208, 216, 20};
        if (font) {
            SDL_Surface* headerSurf = TTF_RenderUTF8_Blended(font, "Algorithms", SDL_Color{220, 226, 238, 255});
            if (headerSurf) {
                SDL_Texture* headerTex = SDL_CreateTextureFromSurface(renderer_, headerSurf);
                if (headerTex) {
                    int tw = 0, th = 0;
                    SDL_QueryTexture(headerTex, nullptr, nullptr, &tw, &th);
                    SDL_Rect dst{listHeader.x, listHeader.y, tw, th};
                    SDL_RenderCopy(renderer_, headerTex, nullptr, &dst);
                    SDL_DestroyTexture(headerTex);
                }
                SDL_FreeSurface(headerSurf);
            }
        }

        for (std::size_t i = 0; i < algNames.size(); ++i) {
            SDL_Rect ar{12, 238 + static_cast<int>(i) * 22, 216, 20};
            SDL_SetRenderDrawColor(renderer_, 235, 238, 243, 255);
            SDL_RenderFillRect(renderer_, &ar);
            SDL_SetRenderDrawColor(renderer_, 185, 193, 204, 255);
            SDL_RenderDrawRect(renderer_, &ar);
            if (algorithmLabels[i].texture) {
                SDL_RenderCopy(renderer_, algorithmLabels[i].texture, nullptr, &algorithmLabels[i].rect);
            }
        }

        SDL_Rect modeHeader{12, 186, 216, 18};
        if (font) {
            SDL_Surface* modeSurf = TTF_RenderUTF8_Blended(font, "Target panel", SDL_Color{220, 226, 238, 255});
            if (modeSurf) {
                SDL_Texture* modeTex = SDL_CreateTextureFromSurface(renderer_, modeSurf);
                if (modeTex) {
                    int tw = 0, th = 0;
                    SDL_QueryTexture(modeTex, nullptr, nullptr, &tw, &th);
                    SDL_Rect dst{modeHeader.x, modeHeader.y, tw, th};
                    SDL_RenderCopy(renderer_, modeTex, nullptr, &dst);
                    SDL_DestroyTexture(modeTex);
                }
                SDL_FreeSurface(modeSurf);
            }
        }

        SDL_Rect footer{panelW, viewportY + viewportH + 8, 800 - panelW, footerH};
        SDL_SetRenderDrawColor(renderer_, 28, 34, 50, 255);
        SDL_RenderFillRect(renderer_, &footer);
        SDL_SetRenderDrawColor(renderer_, 70, 94, 138, 255);
        SDL_RenderDrawLine(renderer_, panelW, footer.y, 800, footer.y);

        // stats panels for left and right
        if (titleLabel.texture) {
            SDL_RenderCopy(renderer_, titleLabel.texture, nullptr, &titleLabel.rect);
        }

        if (font) {
            char buf[256];
            sprintf(buf, "Left: %s", leftRunner_.algorithm.c_str());
            SDL_Surface* sL = TTF_RenderUTF8_Blended(font, buf, {255,255,255,255});
            if (sL) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sL); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 12, footer.y + 10, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sL); }
            sprintf(buf, "Right: %s", rightRunner_.algorithm.c_str());
            SDL_Surface* sR = TTF_RenderUTF8_Blended(font, buf, {255,255,255,255});
            if (sR) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sR); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 240, footer.y + 10, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sR); }

            sprintf(buf, "Comparisons: %zu", leftRunner_.stats.comparisons);
            SDL_Surface* sL2 = TTF_RenderUTF8_Blended(font, buf, {200,200,200,255});
            if (sL2) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sL2); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 12, footer.y + 42, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sL2); }

            sprintf(buf, "Swaps: %zu", leftRunner_.stats.swaps);
            SDL_Surface* sL3 = TTF_RenderUTF8_Blended(font, buf, {200,200,200,255});
            if (sL3) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sL3); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 12, footer.y + 64, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sL3); }

            sprintf(buf, "Passes: %zu", leftRunner_.stats.passes);
            SDL_Surface* sL4 = TTF_RenderUTF8_Blended(font, buf, {200,200,200,255});
            if (sL4) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sL4); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 12, footer.y + 86, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sL4); }

            sprintf(buf, "Comparisons: %zu", rightRunner_.stats.comparisons);
            SDL_Surface* sR2 = TTF_RenderUTF8_Blended(font, buf, {200,200,200,255});
            if (sR2) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sR2); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 240, footer.y + 42, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sR2); }

            sprintf(buf, "Swaps: %zu", rightRunner_.stats.swaps);
            SDL_Surface* sR3 = TTF_RenderUTF8_Blended(font, buf, {200,200,200,255});
            if (sR3) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sR3); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 240, footer.y + 64, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sR3); }

            sprintf(buf, "Passes: %zu", rightRunner_.stats.passes);
            SDL_Surface* sR4 = TTF_RenderUTF8_Blended(font, buf, {200,200,200,255});
            if (sR4) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, sR4); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{panelW + 240, footer.y + 86, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(sR4); }

            sprintf(buf, "%s", statusMessage.c_str());
            SDL_Surface* statusSurf = TTF_RenderUTF8_Blended(font, buf, {240,240,180,255});
            if (statusSurf) { SDL_Texture* t = SDL_CreateTextureFromSurface(renderer_, statusSurf); int tw,th; SDL_QueryTexture(t,nullptr,nullptr,&tw,&th); SDL_Rect d{12, footer.y + 10, tw, th}; SDL_RenderCopy(renderer_, t, nullptr, &d); SDL_DestroyTexture(t); SDL_FreeSurface(statusSurf); }
        }

        SDL_RenderPresent(renderer_);
    }

    if (font) TTF_CloseFont(font);
    for (auto& label : buttonLabels) {
        if (label.texture) SDL_DestroyTexture(label.texture);
    }
    if (leftAssignLabel.texture) SDL_DestroyTexture(leftAssignLabel.texture);
    if (rightAssignLabel.texture) SDL_DestroyTexture(rightAssignLabel.texture);
    if (titleLabel.texture) SDL_DestroyTexture(titleLabel.texture);
    for (auto& label : algorithmLabels) {
        if (label.texture) SDL_DestroyTexture(label.texture);
    }
    TTF_Quit();

    stopWorker();
    return 0;
}

} // namespace sortviz
