# ADR-0004: Use CLI11 for Command-Line Parsing

## Date

2027-01-01

## Status

Accepted

## Context

The executable currently accepts a ROM path as a positional argument, but more configuration options are needed. As they
are added, it will need to interpret command-line arguments, report invalid usage, and provide help to users. The
solution should be portable, easy to integrate and use, and allow the interface to grow without much hassle.

## Decision

Use [CLI11](https://github.com/CLIUtils/CLI11) to parse command-line arguments in the executable.

CLI11 is one of the most versatile libraries for parsing command-line arguments in C++. It offers a wide range of
features, including subcommands and built-in validators, and is easy to use. One drawback is that being header-only
could slow down compilation. Most alternatives have the same drawback, though, and while some libraries are easier to
use, the difference, in my opinion, is not enough to justify choosing them.

## Alternatives considered

- [cxxopts](https://github.com/jarro2783/cxxopts)
    - Lightweight, header-only C++ option parser with support for GNU-style options
    - A simpler choice than CLI11 for a small command-line interface
    - CLI11 offers a broader set of features
- [argparse](https://github.com/p-ranav/argparse)
    - Header-only C++ library with a familiar interface inspired by Python's argparse and support for subcommands
    - CLI11's validation and configuration capabilities make it a better fit for potential future options
- [Lyra](https://github.com/bfgroup/Lyra)
    - Header-only C++ parser with composable options, automatic type conversion and generated usage text
    - CLI11's validation and configuration capabilities make it a better fit for potential future options
- [Boost.ProgramOptions](https://www.boost.org/library/master/program_options/)
    - Supports typed options and reading settings from command-line arguments and configuration files.
    - Especially useful if the project already uses the Boost ecosystem
    - Introduces the additional integration overhead of a Boost dependency for a relatively small executable
- Parse arguments manually
    - Maximum flexibility and control
    - Requires more effort to implement and maintain

## Consequences

- The executable can use CLI11 to define arguments, validate input, and generate help consistently.
- CLI11 is an external dependency that requires additional effort to integrate and manage.
- The command-line interface becomes dependent on CLI11's API and parsing behavior.
