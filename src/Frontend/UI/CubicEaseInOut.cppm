module;
#include <cstdint>
#include <chrono>
export module UI:CubicEaseInOut;

namespace ui {
    /** @brief Interpolates values using a cubic ease-in-out curve. */
    class CubicEaseInOut final {
        public:
            /** @brief The duration type used for easing transitions. */
            using duration = std::chrono::duration<double>;

            /**
             * @brief Creates an easing interpolator with the specified sample count and duration.
             *
             * @param sampleCount The number of samples used for a transition.
             * @param fadeDuration The duration of a transition.
             */
            explicit CubicEaseInOut(const size_t sampleCount, const duration fadeDuration) :
                m_sampleCount { sampleCount }, m_fadeDuration { fadeDuration } { }

            /**
             * @brief Advances the interpolation toward the specified target.
             *
             * @param target The value to interpolate toward.
             * @return The next interpolated value.
             */
            double getNextValue(double target) noexcept;

        private:
            std::size_t m_sampleCount;
            duration m_fadeDuration;
            std::size_t m_transitionSample { };
            double m_value { };
            double m_valueStart { };
            double m_valueTarget { };
            duration m_transitionTime { };
    };
}
