#pragma once

#include <vector>
#include <cstddef>
#include <SDL.h>

namespace sortviz {

class GuiRenderer {
public:
    GuiRenderer(SDL_Renderer* renderer, int width, int height);
    // Render into given viewport rectangle
    void render(const SDL_Rect& viewport, const std::vector<int>& values, std::size_t firstHighlight = static_cast<std::size_t>(-1), std::size_t secondHighlight = static_cast<std::size_t>(-1));

private:
    SDL_Renderer* renderer_;
    int width_;
    int height_;
};

} // namespace sortviz
