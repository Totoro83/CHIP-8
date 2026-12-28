module;
#include <cstdint>
#include <chrono>
export module UI:GainEasing;

namespace ui {
    /** @brief Interpolates values using a cubic ease-in-out curve. */
    export class CubicEaseInOut {
        public:
            /** @brief The duration type used for easing transitions. */
            using duration = std::chrono::duration<double>;

            /**
             * @brief Creates an easing interpolator with the specified sample count and duration.
             *
             * @param sampleCount The number of samples used for a transition.
             * @param fadeDuration The duration of a transition.
             */
            explicit CubicEaseInOut(const size_t sampleCount,
                                    const duration fadeDuration) :
                m_sampleCount { sampleCount }, m_fadeDuration { fadeDuration } { }

            /**
             * @brief Advances the interpolation toward the specified target.
             *
             * @param target The value to interpolate toward.
             * @return The next interpolated value.
             */
            double getNextValue(const double target) noexcept {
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

        private:
            const std::size_t m_sampleCount;
            const duration m_fadeDuration;
            std::size_t m_transitionSample { };
            double m_value { };
            double m_valueStart { };
            double m_valueTarget { };
            duration m_transitionTime { };
    };
}
