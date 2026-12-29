module;
#include <chrono>
#include <span>
export module MVPInterfaces:View;
import UI;

namespace view {
    /** @brief Interface for the interpreter view */
    export class View {
        public:
            /** @brief Returns whether sound is currently playing. */
            [[nodiscard]] virtual bool isPlayingSound() const noexcept = 0;

            /**
             * @brief Starts or stops sound playback.
             *
             * @param playSound True to play sound, false to stop it.
             */
            virtual void setSoundState(bool playSound) = 0;

            /** @brief Returns whether the given CHIP-8 key is pressed. */
            [[nodiscard]] virtual bool isKeyPressed(chip8::Key) const noexcept = 0;

            /** @brief Updates the displayed image with the given pixel colors.
             *
             * @note This could not be instantaneous (for example, it could wait for the VBlank).
             */
            virtual void setImage(std::span<const ui::Color>) = 0;

            /**
             * @brief Processes pending application events.
             *
             * @return True if the application should continue running, false otherwise.
             */
            [[nodiscard]] virtual bool processEvents() = 0;

            /** @brief Returns the elapsed time between the two most recent image updates, in seconds. */
            [[nodiscard]] virtual std::chrono::duration<double> getDeltaTime() const noexcept = 0;

            View() = default;

            View(View&) = default;
            View& operator=(const View&) = default;

            View(View&&) = default;
            View& operator=(View&&) = default;

            virtual ~View() = default;
    };
}
