#include "gui/GuiRenderer.h"

#include <algorithm>

namespace sortviz {

GuiRenderer::GuiRenderer(SDL_Renderer* renderer, int width, int height)
    : renderer_(renderer), width_(width), height_(height) {}

void GuiRenderer::render(const SDL_Rect& viewport, const std::vector<int>& values, std::size_t firstHighlight, std::size_t secondHighlight) {
    if (!renderer_) return;

    // set viewport for drawing bars
    SDL_RenderSetViewport(renderer_, &viewport);

    SDL_SetRenderDrawColor(renderer_, 30, 30, 30, 255);
    SDL_RenderFillRect(renderer_, nullptr);

    if (values.empty()) {
        SDL_RenderSetViewport(renderer_, nullptr);
        return;
    }

    int vw = viewport.w;
    int vh = viewport.h;
    int count = static_cast<int>(values.size());
    int barWidth = std::max(1, vw / count);

    int maxVal = *std::max_element(values.begin(), values.end());
    if (maxVal == 0) maxVal = 1;

    for (int i = 0; i < count; ++i) {
        float ratio = static_cast<float>(values[i]) / static_cast<float>(maxVal);
        int h = static_cast<int>(ratio * (vh - 20));
        SDL_Rect rect{ i * barWidth, vh - h, barWidth - 1, h };

        if (static_cast<std::size_t>(i) == firstHighlight) {
            SDL_SetRenderDrawColor(renderer_, 255, 215, 0, 255); // yellow
        } else if (static_cast<std::size_t>(i) == secondHighlight) {
            SDL_SetRenderDrawColor(renderer_, 220, 20, 60, 255); // red
        } else {
            SDL_SetRenderDrawColor(renderer_, 100, 149, 237, 255); // cornflower
        }

        SDL_RenderFillRect(renderer_, &rect);
    }

    // reset viewport
    SDL_RenderSetViewport(renderer_, nullptr);
}

} // namespace sortviz
