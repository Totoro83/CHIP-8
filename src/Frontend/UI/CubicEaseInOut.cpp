module;
#include <chrono>
module UI;
import :CubicEaseInOut;

namespace ui {
    double CubicEaseInOut::getNextValue(const double target) noexcept {
        if (m_sampleCount == 0 || m_fadeDuration <= duration::zero()) {
            return target;
        }
        if (m_valueTarget != target) {
            m_valueStart = m_value;
            m_valueTarget = target;
            m_transitionSample = 0;
            m_transitionTime = duration::zero();
        }
        if (m_value != target) {
            if (m_transitionSample < m_sampleCount) {
                ++m_transitionSample;
                m_transitionTime = m_transitionSample == m_sampleCount
                                       ? m_fadeDuration
                                       : m_transitionTime + m_fadeDuration / static_cast<double>(m_sampleCount);
            }
            const double progress = m_transitionTime.count() / m_fadeDuration.count();
            const double easedProgress = progress * progress * (3.0 - 2.0 * progress);
            m_value = m_valueStart + (target - m_valueStart) * easedProgress;
        }
        return m_value;
    }
}
