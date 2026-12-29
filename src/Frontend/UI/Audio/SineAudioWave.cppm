module;
#include <cstddef>
export module UI:SineAudioWave;
import :CubicEaseInOut;
import :SineWaveGenerator;

namespace ui {
    /** @brief Generates sine-wave samples with eased playback gain. */
    export class SineAudioWave final {
        public:
            /**
             * @brief Creates a sine-wave sample generator with the specified sound and fade parameters.
             *
             * @param frequency The frequency of the generated wave, in hertz.
             * @param amplitude The amplitude of the generated wave.
             * @param phase The initial phase of the generated wave, in radians.
             * @param sampleRate The number of samples generated per second.
             * @param fadeSampleCount The number of samples used for gain transitions when playback starts or stops.
             */
            SineAudioWave(double frequency, double amplitude, double phase, double sampleRate,
                          std::size_t fadeSampleCount);

            /** @brief Returns the next sample, fading the gain according to whether playback is requested. */
            float getNextSample(bool shouldPlay) noexcept;

            /** @brief Returns whether the playback gain has reached silence. */
            [[nodiscard]] bool isSilent() const noexcept { return m_gain == 0.0f; }

        private:
            SineWaveGenerator m_sineWaveGenerator;
            CubicEaseInOut m_gainEasing;
            double m_gain { };
    };
}
