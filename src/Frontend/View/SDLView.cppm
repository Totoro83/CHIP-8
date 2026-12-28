module;
#include <chrono>
#include <span>
export module SDLView;
export import MVPInterfaces;
import UI;

namespace view {
    /** @brief SDL implementation of the View. */
    export class SDLView final : public View {
        public:
            explicit SDLView(const ui::Size framebufferSize) :
                m_window { m_application.createFramebufferWindow("CHIP-8", framebufferSize, 16) } { }

            [[nodiscard]] bool isPlayingSound() const noexcept override {
                return m_audioSineWave.isPlaying();
            }

            void setSoundState(const bool playSounds) override {
                m_audioSineWave.setPlaying(playSounds);
            }

            [[nodiscard]] bool isKeyPressed(const chip8::Key key) const noexcept override {
                return m_keyboardInput.isPressed(key);
            }

            void setImage(const std::span<const ui::Color> pixels) override {
                std::ranges::copy(pixels, m_window.frameBuffer().begin());
                m_window.Update();
            }

            [[nodiscard]] bool processEvents() override {
                return m_application.processEvents();
            }

            [[nodiscard]] std::chrono::duration<double> getDeltaTime() const noexcept override {
                return m_window.getDeltaTime();
            }

        private:
            ui::Application m_application { };
            ui::KeyboardInput m_keyboardInput { };
            ui::SineAudioWavePlayer m_audioSineWave { m_application.createSineWave(4000) };
            ui::FramebufferWindow m_window;
    };
}
