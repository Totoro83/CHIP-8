module;
#include <cmath>
#include <cstddef>
#include <SDL3/SDL.h>
#include <thread>
module UI;
import :SineAudioWave;

namespace ui {
    namespace {
        constexpr int sampleRate = 48000;

        // This estimates how many samples to wait (expressed as a multiple of the number of samples contained in an
        // SDL audio buffer) to avoid audio artifacts when SineAudioWavePlayer is destroyed. Note that this value was
        // determined by trial and error and is only an educated guess. It may be inaccurate on some devices or under
        // certain conditions.
        constexpr int buffersToWaitAtDestruction = 3;
    }

    SineAudioWavePlayer::~SineAudioWavePlayer() {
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

    SineAudioWavePlayer::SineAudioWavePlayer(const double frequency, const double amplitude, const double phase,
                                             const std::chrono::duration<double> fadeDuration) :
        m_sineAudioWave {
            frequency, amplitude, phase, sampleRate,
            static_cast<size_t>(std::round(sampleRate * fadeDuration.count()))
        },
        m_stream { &createAudioStream(), &SDL_DestroyAudioStream } {
        SDL_ResumeAudioStreamDevice(m_stream.get());
    }

    SDL_AudioStream& SineAudioWavePlayer::createAudioStream() {
        SDL_AudioSpec spec;
        spec.format = SDL_AUDIO_F32;
        spec.channels = 1;
        spec.freq = sampleRate;

        const auto stream =
                SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, audioCallback, this);

        if (stream == nullptr) {
            throw std::runtime_error { SDL_GetError() };
        }

        return *stream;
    }

    void SineAudioWavePlayer::audioCallback(void *userData, SDL_AudioStream *stream, const int additionalAmount,
                                            [[maybe_unused]] int totalAmount) {
        auto& self = *static_cast<SineAudioWavePlayer*>(userData);

        const size_t sampleCount = additionalAmount / sizeof(float);
        self.m_buffer.resize(sampleCount);

        for (auto sample = 0; sample < sampleCount; sample++) {
            self.m_buffer[sample] = self.m_sineAudioWave.getNextSample(self.m_state == State::Playing);
        }

        SDL_PutAudioStreamData(stream, self.m_buffer.data(), static_cast<int>(sampleCount * sizeof(float)));

        if (self.m_sineAudioWave.isSilent() && self.m_state == State::RequestedShutdown) {
            self.setState(State::ShutdownComplete);
        }
    }
}
