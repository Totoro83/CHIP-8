module;
#include <cmath>
module UI;
import :SineWaveGenerator;

namespace ui {
    float SineWaveGenerator::getNextSample(const double gain) noexcept {
        const auto sample = static_cast<float>(m_amplitude * gain * std::sin(m_phase));

        m_phase += m_phaseIncrement;

        if (m_phase >= maxPhase) {
            m_phase -= maxPhase;
        }
        return sample;
    }
}
