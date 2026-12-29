module;
#include <chrono>
export module UI:SineAudioWave;
import :CubicEaseInOut;
import :SineWaveGenerator;

namespace ui {
    /** @brief Generates sine-wave samples with eased playback gain. */
    class SineAudioWave final {
        public:
            using duration = std::chrono::duration<double>;

            /**
             * @brief Creates a sine-wave sample generator with the specified sound and fade parameters.
             *
             * @param frequency The frequency of the generated wave, in hertz.
             * @param amplitude The amplitude of the generated wave.
             * @param phase The initial phase of the generated wave, in radians.
             * @param sampleRate The number of samples generated per second.
             * @param fadeDuration The duration of gain transitions when playback starts or stops.
             *
             * @throws std::out_of_range if fadeDuration is not positive.
             */
            SineAudioWave(double frequency, double amplitude, double phase, double sampleRate, duration fadeDuration);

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
