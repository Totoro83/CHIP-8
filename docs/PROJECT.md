# Project Overview

## Purpose

The main purpose of this project is to refresh my somewhat rusty C++ knowledge and practice the language's new features.
That's why I decided to build a CHIP-8 interpreter. It is a manageable project, perfect for brushing up on the language
and learning without spending too much time.

I decided to use C++23 because it is currently the latest version of the language that is widely supported. In certain
cases there are some features that are not supported well enough, though, and I prefer not to use them in that case. A
notable example is the `std` module, which is not yet well supported by many toolchains and by CMake. I decided to use
modules throughout my own code, but I will still use the standard library headers. Similar cases may
emerge as I progress.

## Scope

I haven't yet decided how much I want to implement. My first goal is to build an MVP and then decide whether I want to
continue with additional features. In the MVP, I'd like to have a working interpreter with the following features:

- ROM loading
- Full support for the original CHIP-8 instruction set
- Timers
- Pixel-perfect graphical output (uniform integer scaling)
- Sound support (buzzer)
- Keyboard input (without key remapping)

The possible extensions are practically unlimited, but here are a few I might consider later:

- Support for different CHIP-8 variants
- Debugger
- Configurable quirks
- Support for multiple toolkits
- Save states
- Porting to WebAssembly
- Support for different input devices and key remapping