module;
#include <chrono>
module UI;
import :SineAudioWave;


namespace ui {
    namespace {
        size_t getFadeSampleCount(const SineAudioWave::duration fadeDuration, const double sampleRate) {
            if (fadeDuration <= SineAudioWave::duration::zero()) {
                throw std::out_of_range("Fade duration must be greater than zero.");
            }
            return static_cast<std::size_t>(std::ceil(fadeDuration.count() * sampleRate));
        }
    }

    SineAudioWave::SineAudioWave(const double frequency, const double amplitude, const double phase,
                                 const double sampleRate, const duration fadeDuration) :
        m_sineWaveGenerator { frequency, amplitude, phase, sampleRate },
        m_gainEasing { getFadeSampleCount(fadeDuration, sampleRate), fadeDuration } { }

    float SineAudioWave::getNextSample(const bool shouldPlay) noexcept {
        m_gain = m_gainEasing.getNextValue(shouldPlay ? 1.0f : 0.0f);
        return m_sineWaveGenerator.getNextSample(m_gain);
    }
}
