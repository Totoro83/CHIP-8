module;
#include <cstddef>
module UI;
import :SineAudioWave;

namespace ui {
    SineAudioWave::SineAudioWave(const double frequency, const double amplitude, const double phase,
                                 const double sampleRate, const std::size_t fadeSampleCount) :
        m_sineWaveGenerator { frequency, amplitude, phase, sampleRate },
        m_gainEasing { fadeSampleCount } { }

    float SineAudioWave::getNextSample(const bool shouldPlay) noexcept {
        m_gain = m_gainEasing.getNextValue(shouldPlay ? 1.0f : 0.0f);
        return m_sineWaveGenerator.getNextSample(m_gain);
    }
}
