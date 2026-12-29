module;
#include <cstddef>
export module UI:CubicEaseInOut;

namespace ui {
    /** @brief Interpolates values using a cubic ease-in-out curve. */
    export class CubicEaseInOut final {
        public:
            /**
             * @brief Creates an easing interpolator with the specified sample count.
             *
             * @param sampleCount The number of samples used for a transition.
             */
            explicit CubicEaseInOut(const std::size_t sampleCount) : m_sampleCount { sampleCount } { }

            /**
             * @brief Advances the interpolation toward the specified target.
             *
             * @param target The value to interpolate toward.
             * @return The next interpolated value.
             */
            double getNextValue(double target) noexcept;

            /** @brief Returns the current interpolated value. */
            [[nodiscard]] double getValue() const noexcept { return m_value; }

            /** @brief Immediately sets the current value and target, skipping the transition.
             *
             * @param target The value to set.
             */
            void jumpTo(const double target) noexcept {
                m_valueTarget = m_value = target;
            }

        private:
            std::size_t m_sampleCount;
            std::size_t m_transitionSample { };
            double m_value { };
            double m_valueStart { };
            double m_valueTarget { };
    };
}
