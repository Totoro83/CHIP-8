module;
#include <stdexcept>
export module ParseCLI:ParseError;

namespace cli {
    export class parseError : public std::runtime_error {
        public:
            explicit parseError(const int exit_code) : std::runtime_error("Parse error"), exit_code { exit_code } { }

            int exit_code;
    };
}
