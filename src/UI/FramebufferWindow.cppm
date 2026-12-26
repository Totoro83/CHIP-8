module;
#include <memory>
#include <string_view>
#include <SDL3/SDL.h>
export module UI:FramebufferWindow;
import :Framebuffer;
import :Color;

namespace ui {
    /**
     * @brief Represents an SDL3 window with a connected framebuffer.
     * @tparam FrameBufferWidth Width of the framebuffer in pixels.
     * @tparam FrameBufferHeight Height of the framebuffer in pixels.
     */
    export template <size_t FrameBufferWidth, size_t FrameBufferHeight>
    class FramebufferWindow final {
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
            }

        private:
            /**
             * @brief Creates a window and its renderer for the given framebuffer size.
             * @param title Title displayed by the window.
             *
             * @param width Initial width of the window.
             * @param height Initial height of the window.
             * @param background Color used to clear the window
             *
             * @note The window width and height does not necessarily correspond to the framebuffer size.
             */
            explicit FramebufferWindow(const std::string_view title, const size_t width = FrameBufferWidth,
                                       const size_t height = FrameBufferHeight, const Color background = Color::Black) :
                m_window {
                    SDL_CreateWindow(title.data(), static_cast<int>(width), static_cast<int>(height),
                                     SDL_WINDOW_RESIZABLE),
                    &SDL_DestroyWindow
                },
                m_renderer { SDL_CreateRenderer(m_window.get(), nullptr), &SDL_DestroyRenderer },
                m_framebuffer { *m_renderer } {
                SDL_SetRenderVSync(m_renderer.get(), 1);
                SDL_SetRenderDrawColor(m_renderer.get(), background.r, background.g, background.b, 0xFF);
                SDL_SetRenderLogicalPresentation(m_renderer.get(), FrameBufferWidth, FrameBufferHeight,
                                                 SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
            }

            std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> m_window;
            std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> m_renderer;
            Framebuffer<FrameBufferWidth, FrameBufferHeight> m_framebuffer;
    };
}
