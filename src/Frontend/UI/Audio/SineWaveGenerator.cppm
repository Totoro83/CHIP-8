module;
#include <numbers>
export module UI:SineWaveGenerator;

namespace ui {
    /** @brief Generates samples for a sine wave. */
    export class SineWaveGenerator final {
        static constexpr double maxPhase = 2.0 * std::numbers::pi;

        public:
            /**
             * @brief Creates a sine-wave generator with the specified parameters.
             *
             * @param frequency The frequency of the generated wave, in hertz.
             * @param amplitude The amplitude of the generated wave.
             * @param phase The initial phase of the generated wave, in radians.
             * @param sampleRate The number of samples generated per second.
             */
            SineWaveGenerator(const double frequency, const double amplitude, const double phase,
                              const double sampleRate) :
                m_amplitude { amplitude }, m_phase { phase },
                m_phaseIncrement { maxPhase * frequency / sampleRate } { }

            /** @brief Returns the next sample, scaled by the specified gain. */
            float getNextSample(double gain) noexcept;

        private:
            double m_amplitude;
            double m_phase;
            double m_phaseIncrement;
    };
}
