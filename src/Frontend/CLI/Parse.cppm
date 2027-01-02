export module ParseCLI;
export import :Configuration;
export import :ParseError;
import Quirks;

namespace cli {
    export Configuration parseArguments(int argc, char *argv[]);
}
