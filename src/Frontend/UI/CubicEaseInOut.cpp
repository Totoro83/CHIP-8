module;
#include <cmath>
module UI;
import :CubicEaseInOut;

namespace ui {
    double CubicEaseInOut::getNextValue(const double target) noexcept {
        if (m_sampleCount == 0) {
            return target;
        }
        if (m_valueTarget != target) {
            m_valueStart = m_value;
            m_valueTarget = target;
            m_transitionSample = 0;
        }
        if (m_value != target) {
            if (m_transitionSample < m_sampleCount) {
                ++m_transitionSample;
            }
            const double progress = static_cast<double>(m_transitionSample) / static_cast<double>(m_sampleCount);
            const double easedProgress = progress * progress * (3.0 - 2.0 * progress);
            m_value = std::lerp(m_valueStart, target, easedProgress);
        }
        return m_value;
    }
}
