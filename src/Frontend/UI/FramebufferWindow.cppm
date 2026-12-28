module;
#include <chrono>
#include <memory>
#include <ratio>
#include <string_view>
#include <SDL3/SDL.h>
export module UI:FramebufferWindow;
import :Framebuffer;
import Color;
import Size;

namespace ui {
    /**
     * @brief Represents an SDL3 window with a connected framebuffer.
     */
    export class FramebufferWindow final {
        friend class Application;

        public:
            /** @brief Returns the reference to the window's framebuffer. */
            decltype(auto) frameBuffer(this auto&& self) noexcept {
                return (self.m_framebuffer);
            }

            /** @brief Updates the window with the current framebuffer content */
            void Update() noexcept {
                SDL_RenderClear(m_renderer.get());
                m_framebuffer.Render();
                m_previousPerformanceCounter = m_currentPerformanceCounter;
                m_currentPerformanceCounter = SDL_GetPerformanceCounter();
            }

            [[nodiscard]] std::chrono::duration<double> getDeltaTime() const noexcept {
                return std::chrono::duration<float> {
                    static_cast<double>(m_currentPerformanceCounter - m_previousPerformanceCounter) /
                    static_cast<double>(m_performanceFrequency)
                };
            }

        private:
            /**
             * @brief Creates a window and its renderer for the given framebuffer size.
             *
             * @param title Title displayed by the window.
             * @param framebufferSize Dimensions of the framebuffer in pixels.
             * @param background Color used to clear the window
             * @param pixelMultiplier is the initial number of screen pixels for every side of a framebuffer pixel
             *
             * @note The window width and height does not necessarily correspond to the framebuffer size.
             */
            explicit FramebufferWindow(const std::string_view title,
                                       const Size framebufferSize,
                                       const size_t pixelMultiplier = 16,
                                       const Color background = Color::Black) :
                m_window {
                    SDL_CreateWindow(title.data(), static_cast<int>(framebufferSize.width * pixelMultiplier),
                                     static_cast<int>(framebufferSize.height * pixelMultiplier),
                                     SDL_WINDOW_RESIZABLE),
                    &SDL_DestroyWindow
                },
                m_renderer { SDL_CreateRenderer(m_window.get(), nullptr), &SDL_DestroyRenderer },
                m_framebuffer { *m_renderer, framebufferSize } {
                SDL_SetRenderVSync(m_renderer.get(), 1);
                SDL_SetRenderDrawColor(m_renderer.get(), background.r, background.g, background.b, 0xFF);
                SDL_SetRenderLogicalPresentation(m_renderer.get(), static_cast<int>(framebufferSize.width),
                                                 static_cast<int>(framebufferSize.height),
                                                 SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
            }

            std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> m_window;
            std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> m_renderer;
            Framebuffer m_framebuffer;
            Uint64 m_previousPerformanceCounter { SDL_GetPerformanceCounter() };
            Uint64 m_currentPerformanceCounter { m_previousPerformanceCounter };
            const Uint64 m_performanceFrequency { SDL_GetPerformanceFrequency() };
    };
}
