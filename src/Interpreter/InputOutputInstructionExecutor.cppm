export module Interpreter:InputOutputInstructionExecutor;
import :GenericInstructionExecutor;

namespace chip8 {
    enum class InputOutputOperation {
        GetDelayTimer = 0x07,
        SetDelayTimer = 0x15,
        SetSoundTimer = 0x18,
        IncrementIRegister = 0x1E,
        GetDigitSpriteAddress = 0x29,
        ExtractBCD = 0x33,
        StoreInMemory = 0x55,
        ReadFromMemory = 0x65,
        WaitForKeyPress = 0x0A,
    };

    class InputOutputInstructionExecutor final : public GenericInstructionExecutor {
        public:
            explicit InputOutputInstructionExecutor(Hardware& hardware) : GenericInstructionExecutor(hardware) { }

            AdditionalInstructionEffect operator()(InputOutputOperation operation, VxRegister reg) const noexcept;

        private:
            enum class MemoryCopyDirection {
                ToMemory,
                ToRegister,
            };

            void copyBetweenRegistersAndMemory(MemoryCopyDirection direction, VxRegister lastRegister) const noexcept;
    };
}
