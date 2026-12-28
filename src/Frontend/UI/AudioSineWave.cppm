module;
#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <thread>
#include <SDL3/SDL.h>
#include <vector>
export module UI:Audio;
import :GainEasing;

namespace ui {
    /**
     * @brief Generates sine-wave audio stream.
     *
     * @note Destruction takes some time to prevent audio artifacts from abruptly ending playback.
     */
    export class AudioSineWave {
        friend class Application;

        static constexpr int sampleRate = 48000;

        // This estimates how many samples to wait (expressed as a multiple of the number of samples contained in an
        // SDL audio buffer) to avoid audio artifacts when AudioSineWave is destroyed. Note that this value was
        // determined by trial and error and is only an educated guess. It may be inaccurate on some devices or under
        // certain conditions.
        static constexpr int buffersToWaitAtDestruction = 3;

        public:
            /** @brief Returns whether the audio source is currently playing. */
            bool isPlaying() const noexcept { return m_state == State::Playing; }

            /** @brief Starts or stops playback of the audio source. */
            void setPlaying(const bool isPlaying) noexcept {
                m_state = isPlaying ? State::Playing : State::Stopped;
            }

            ~AudioSineWave() {
                m_state = State::RequestedShutdown;

                auto stopState = m_state.load();
                while (m_state != State::ShutdownComplete) {
                    m_state.wait(stopState);
                    stopState = m_state;
                }

                SDL_FlushAudioStream(m_stream.get());

                SDL_AudioSpec spec { };
                int sampleFrames { };
                SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, &sampleFrames);
                const double waitTime = static_cast<double>(sampleFrames) / spec.freq;

                std::this_thread::sleep_for(std::chrono::duration<double> { waitTime * buffersToWaitAtDestruction });
            }

        private:
            enum class State {
                Stopped,
                Playing,
                RequestedShutdown,
                ShutdownComplete
            };

            static std::size_t getFadeSampleCount(const std::chrono::duration<double> fadeDuration) {
                if (fadeDuration <= std::chrono::duration<double>::zero()) {
                    return 0;
                }
                return static_cast<std::size_t>(std::ceil(fadeDuration.count() * sampleRate));
            }

            explicit AudioSineWave(const double frequency, const double amplitude = 1, const double phase = 0,
                                   const std::chrono::duration<double> fadeDuration =
                                           std::chrono::milliseconds { 10 }) :
                m_frequency { frequency }, m_amplitude { amplitude }, m_phase { phase },
                m_gainEasing { getFadeSampleCount(fadeDuration), fadeDuration },
                m_spec { createSpec() }, m_stream { &createAudioStream(), &SDL_DestroyAudioStream } {
                SDL_ResumeAudioStreamDevice(m_stream.get());
            }

            static SDL_AudioSpec createSpec() {
                SDL_AudioSpec spec;
                spec.format = SDL_AUDIO_F32;
                spec.channels = 1;
                spec.freq = sampleRate;
                return spec;
            }

            SDL_AudioStream& createAudioStream() {
                const auto stream =
                        SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &m_spec, audioCallback, this);
                if (stream == nullptr) {
                    throw std::runtime_error { SDL_GetError() };
                }
                return *stream;
            }

            static void audioCallback(void *userData, SDL_AudioStream *stream,
                                      const int additionalAmount, [[maybe_unused]] int totalAmount) {
                auto& self = *static_cast<AudioSineWave*>(userData);

                const size_t sampleCount = additionalAmount / sizeof(float);
                self.m_buffer.resize(sampleCount);

                const double phaseIncrement = 2.0 * std::numbers::pi * self.m_frequency / sampleRate;

                for (auto sample = 0; sample < sampleCount; sample++) {
                    const auto state = self.m_state.load();

                    const double targetGain = state == State::Playing ? 1.0 : 0.0;
                    self.m_gain = self.m_gainEasing.getNextValue(targetGain);

                    if (state == State::ShutdownComplete) {
                        self.m_buffer[sample] = 0.0F;
                        continue;
                    }

                    self.m_buffer[sample] = static_cast<float>(self.m_amplitude * self.m_gain * std::sin(self.m_phase));
                    self.m_phase += phaseIncrement;
                    if (self.m_phase >= 2.0 * std::numbers::pi) {
                        self.m_phase -= 2.0 * std::numbers::pi;
                    }
                }

                SDL_PutAudioStreamData(stream, self.m_buffer.data(), static_cast<int>(sampleCount * sizeof(float)));

                if (self.m_gain == 0.0 && self.m_state == State::RequestedShutdown) {
                    self.m_state = State::ShutdownComplete;
                    self.m_state.notify_all();
                }
            }

            double m_frequency;
            double m_amplitude;
            double m_phase;
            CubicEaseInOut m_gainEasing;
            SDL_AudioSpec m_spec;
            std::unique_ptr<SDL_AudioStream, decltype(&SDL_DestroyAudioStream)> m_stream;
            std::atomic<State> m_state { State::Stopped };
            std::vector<float> m_buffer { };
            double m_gain { };
    };
}
