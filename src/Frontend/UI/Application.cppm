module;
#include <chrono>
#include <string_view>
#include <SDL3/SDL.h>
export module UI:Application;
import :FramebufferWindow;
import Size;
import :Audio;

namespace ui {
    /** @brief Manages a SDL3 application, and application flow. */
    export class Application final {
        public:
            Application() {
                if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
                    throw std::runtime_error { SDL_GetError() };
                }
            }

            Application(Application&) = delete;
            Application& operator=(Application&) = delete;

            Application(Application&&) = default;
            Application& operator=(Application&&) = default;

            /**
             * @brief Processes pending events.
             *
             * @return true if the application is meant to continue its execution.
             */
            bool processEvents() {
                SDL_Event event;
                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_EVENT_QUIT)
                        return false;
                }
                return true;
            }

            /**
             * @brief Creates a framebuffer window.
             *
             * @param title Title displayed by the window.
             * @param framebufferSize Dimensions of the framebuffer in pixels.
             * @param pixelMultiplier is the initial number of screen pixels for every side of a framebuffer pixel.
             */
            [[nodiscard]] FramebufferWindow createFramebufferWindow(const std::string_view title,
                                                                    const Size framebufferSize,
                                                                    const size_t pixelMultiplier = 16) {
                return FramebufferWindow { title, framebufferSize, pixelMultiplier };
            }

            /**
             * @brief Creates a sine-wave audio source.
             *
             * @param frequency The tone frequency in hertz.
             * @param amplitude The tone amplitude.
             * @param phase The initial phase in radians.
             * @param fadeDuration The time used to fade the audio when playback starts or stops.
             */
            [[nodiscard]] SineAudioWavePlayer createSineWave(const double frequency, const double amplitude = 1,
                                                             const double phase = 0,
                                                             const std::chrono::duration<double> fadeDuration =
                                                                     std::chrono::milliseconds { 15 }) {
                return SineAudioWavePlayer { frequency, amplitude, phase, fadeDuration };
            }

            ~Application() {
                SDL_Quit();
            }
    };
}
