module;
#include <functional>
#include <stack>
export module Interpreter:InstructionExecutor;
import :GenericInstructionExecutor;
import :Quirks;

namespace chip8 {
    enum class InstructionCategory {
        Miscellaneous = 0x0,
        AbsoluteJump = 0x1,
        StartSubroutine = 0x2,
        SkipIfEqualToValue = 0x3,
        SkipIfNotEqualToValue = 0x4,
        SkipIfEqualToRegister = 0x5,
        StoreInVxRegister = 0x6,
        AddToVxRegister = 0x7,
        BinaryOperation = 0x8,
        SkipIfNotEqualToRegister = 0x9,
        StoreInIRegister = 0xA,
        IndexedJump = 0xB,
        GenerateRandomNumber = 0xC,
        DrawSprite = 0xD,
        Keys = 0xE,
        InputOutput = 0xF
    };

    class InstructionExecutor final : GenericInstructionExecutor {
        public:
            InstructionExecutor(Hardware& hardware, std::function<uint8_t()> randomGeneratorFunction,
                                const Quirks quirks) :
                GenericInstructionExecutor(hardware), m_randomGeneratorFunction { std::move(randomGeneratorFunction) },
                m_quirks(quirks) { }

            AdditionalInstructionEffect operator()(uint16_t instruction) const noexcept;
            std::function<uint8_t()> m_randomGeneratorFunction;
            Quirks m_quirks;
    };
}
