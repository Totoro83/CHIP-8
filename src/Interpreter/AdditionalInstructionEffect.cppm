export module Interpreter:AdditionalInstructionEffect;

/**
 * @brief Specifies additional effects during the normal fetch-and-execute cycle.
 */
export enum class AdditionalInstructionEffect {
    /**
     * @brief No additional effect.
     */
    None,

    /**
     * @brief Skip the next instruction.
     */
    SkipNextInstruction,

    /**
     * @brief Don't increment the program counter after executing the instruction.
     */
    DontIncrementProgramCounter,
};
