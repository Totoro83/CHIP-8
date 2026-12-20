module;
#include <cstdint>
export module Interpreter:MemoryMap;
import :Memory;

namespace chip8 {
    /** @brief Defines the memory addresses used by the CHIP-8 interpreter. */
    export class MemoryMap final {
        public:
            /**
             * @brief The starting address of the ROM in memory.
             *
             * Represents the initial memory address where the ROM (Read-Only Memory) is loaded in the system.
             * It is used to set the program counter to the correct starting point for executing the ROM instructions.
             */
            static constexpr uint16_t RomStart = Memory::RomStart;
    };
}