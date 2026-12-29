module;
#include <atomic>
#include <chrono>
#include <cstddef>
#include <memory>
#include <SDL3/SDL.h>
#include <vector>
export module UI:Audio;
import :SineAudioWave;

namespace ui {
    /**
     * @brief Generates sine-wave audio stream.
     *
     * @note Destruction takes some time to prevent audio artifacts from abruptly ending playback.
     */
    export class SineAudioWavePlayer final {
        friend class Application;

        public:
            /** @brief Returns whether playback is requested. */
            bool isPlaying() const noexcept {
                return m_state == State::Playing;
            }

            /** @brief Starts or stops playback of the audio source. */
            void setPlaying(const bool isPlaying) noexcept {
                m_state = isPlaying ? State::Playing : State::Stopped;
            }

            ~SineAudioWavePlayer();

        private:
            enum class State {
                Stopped,
                Playing,
                RequestedShutdown,
                ShutdownComplete
            };

            SineAudioWavePlayer(double frequency, double amplitude, double phase,
                                std::chrono::duration<double> fadeDuration);

            SDL_AudioStream& createAudioStream();

            static void audioCallback(void *userData, SDL_AudioStream *stream, int additionalAmount, int totalAmount);

            void setState(const State state) noexcept {
                m_state = state;
                m_state.notify_all();
            }

            SineAudioWave m_sineAudioWave;
            std::unique_ptr<SDL_AudioStream, decltype(&SDL_DestroyAudioStream)> m_stream;
            std::atomic<State> m_state { State::Stopped };
            std::vector<float> m_buffer { };
    };
}
