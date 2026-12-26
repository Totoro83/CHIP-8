module;
#include <string_view>
#include <SDL3/SDL.h>
export module UI:Application;
import :FramebufferWindow;

namespace ui {
    /** @brief Manages a SDL3 application, and application flow. */
    export class Application final {
        public:
            Application() {
                SDL_Init(SDL_INIT_VIDEO);
            }

            Application(Application&) = delete;
            Application& operator=(Application&) = delete;

            Application(Application&&) = default;
            Application& operator=(Application&&) = default;

            /**
             * @brief Processes pending events and waits before the next frame.
             *
             * @return true if the application is meant to continue its execution
             */
            bool processEvents() {
                SDL_Event event;
                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_EVENT_QUIT)
                        return false;
                }
                return true;
            }

            /** @brief Creates a framebuffer window. */
            template <size_t FrameBufferWidth, size_t FrameBufferHeight>
            FramebufferWindow<FrameBufferWidth, FrameBufferHeight> createFramebufferWindow(const std::string_view title,
                const size_t width, const size_t height) {
                return FramebufferWindow<FrameBufferWidth, FrameBufferHeight> { title, width, height };
            }

            /**
             * @brief Creates a framebuffer window.
             *
             * @param pixelMultiplier is the initial number of screen pixels for every side of a framebuffer pixel
             */
            template <size_t FrameBufferWidth, size_t FrameBufferHeight>
            FramebufferWindow<FrameBufferWidth, FrameBufferHeight> createFramebufferWindow(const std::string_view title,
                const size_t pixelMultiplier) {
                return FramebufferWindow<FrameBufferWidth, FrameBufferHeight> {
                    title, FrameBufferWidth * pixelMultiplier, FrameBufferHeight * pixelMultiplier
                };
            }

            ~Application() {
                SDL_Quit();
            }
    };
}
