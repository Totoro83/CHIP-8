module;
#include <string_view>
#include <SDL3/SDL.h>
export module UI:Application;
import :Window;

namespace ui {
    export class Application final {
        public:
            Application() {
                SDL_Init(SDL_INIT_VIDEO);
            }

            Application(Application&) = delete;
            Application& operator=(Application&) = delete;

            Application(Application&&) = default;
            Application& operator=(Application&&) = default;

            bool waitForNextFrame() {
                SDL_Event event;
                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_EVENT_QUIT)
                        return false;
                }
                SDL_Delay(16);
                return true;
            }

            Window createWindow(const std::string_view title, const size_t width, const size_t height) {
                return Window { title, width, height };
            }

            ~Application() {
                SDL_Quit();
            }
    };
}
