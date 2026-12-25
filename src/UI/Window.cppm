module;
#include <memory>
#include <string_view>
#include <SDL3/SDL.h>
export module UI:Window;

namespace ui {
    /** @brief Represents a SDL3 window. */
    export class Window final {
        public:
            Window(const std::string_view title, const size_t width, const size_t height) :
                m_window {
                    SDL_CreateWindow(title.data(), static_cast<int>(width), static_cast<int>(height),
                                     SDL_WINDOW_RESIZABLE),
                    &SDL_DestroyWindow
                } { }

        private:
            std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> m_window;
    };
}
