module;
#include <chrono>
#include <span>
export module MVPInterfaces:Model;
import Chip8Key;

namespace model {
    /** @brief Interface for the interpreter model. */
    export class Model {
        public:
            /** @brief Advances the simulation for the given duration. */
            virtual void simulateFor(std::chrono::duration<double>) noexcept = 0;

            /** @brief Returns whether the interpreter is currently playing sound. */
            [[nodiscard]] virtual bool isPlayingSound() const noexcept = 0;

            /** @brief Sets the given CHIP-8 key to pressed when true, or released when false. */
            virtual void setKey(chip8::Key, bool) = 0;

            /** @brief Returns a read-only view of the screen pixels, with true representing a lit pixel. */
            [[nodiscard]] virtual std::span<const bool> getScreenData() noexcept = 0;

            /** @brief Loads the given ROM bytes into the model. */
            virtual void loadROM(std::span<const uint8_t>) = 0;

            Model() = default;

            Model(const Model&) = default;
            Model& operator=(const Model&) = default;

            Model(Model&&) = default;
            Model& operator=(Model&&) = default;

            virtual ~Model() = default;
    };
}
