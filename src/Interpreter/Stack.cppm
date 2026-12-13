module;
#include <cstdint>
#include <stack>
export module Interpreter:Stack;

namespace chip8 {
    /**
     * @brief A stack of 16-bit values for the interpreter.
     */
    class Stack final : std::stack<uint16_t> {
        public:
            /**
             * @brief The type of values stored in the stack.
             */
            using value_type = value_type;

            /**
             * @brief The type used to represent the stack size.
             */
            using size_type = size_type;

            /**
             * @brief The type of const references to values stored in the stack.
             */
            using const_reference = const_reference;

            /**
             * @brief Retrieves a const reference to the top value.
             *
             * @note The stack must not be empty.
             */
            [[nodiscard]] const_reference top() const noexcept {
                return base::top();
            }

            /**
             * @brief Removes the top value.
             *
             * @note The stack must not be empty.
             */
            using std::stack<uint16_t>::pop;

            /**
             * @brief Checks whether the stack is empty.
             */
            using std::stack<uint16_t>::empty;

            /**
             * @brief Retrieves the number of values in the stack.
             */
            using std::stack<uint16_t>::size;

            /**
             * @brief Adds a value to the top of the stack.
             *
             * @throws std::out_of_range if the value is greater than 0xFFF.
             */
            // Value is always captured by value because it is just a 16 bit value
            void push(const value_type value) {
                if (value > 0xFFF)
                    throw std::out_of_range("Value is too big");
                base::push(value);
            };

            /**
             * @brief Exchanges the contents with another stack.
             */
            void swap(Stack& other) noexcept {
                base::swap(other);
            }

            /**
             * @brief Exchanges the contents of two stacks.
             */
            friend void swap(Stack& lhs, Stack& rhs) noexcept {
                lhs.swap(rhs);
            }

        private:
            using base = std::stack<uint16_t>;
    };
}
