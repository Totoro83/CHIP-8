module;
#include <functional>
#include <stack>
export module Interpreter:InstructionExecutor;
import :GenericInstructionExecutor;

namespace chip8 {
    class InstructionExecutor final : GenericInstructionExecutor {
        public:
            explicit InstructionExecutor(Hardware& hardware, std::function<uint8_t()> randomGeneratorFunction) :
                GenericInstructionExecutor(hardware),
                m_randomGeneratorFunction { std::move(randomGeneratorFunction) } { }

            AdditionalInstructionEffect operator()(uint16_t instruction) const noexcept;
            std::function<uint8_t()> m_randomGeneratorFunction;
    };
}
