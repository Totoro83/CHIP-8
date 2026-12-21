# ADR-0002: Use a fixed duration for Instruction Timing

## Date

2026-12-21

## Status

Implemented

## Context

The interpreter needs to represent the time taken by instructions and to schedule CHIP-8 timers, which tick at 60 Hz.
Instruction rates and timer rates may vary between interpreters and configurations, so the chosen time representation
should support a useful range of frequencies with sufficiently small error.

## Decision

Use a fixed `Duration` type for instruction timing, with a `std::chrono::duration` ratio corresponding to a 3 GHz clock
(one tick every 1/3,000,000,000 of a second), rather than making `Interpreter` a template over the timing
representation.

A templated `Interpreter` could make the timing representation configurable. However, that flexibility adds complexity,
as many classes would end up to be template. A fixed `Duration` type with a clock ratio of 3 GHz provides a resolution
of one third of a nanosecond. At this resolution, 60 Hz is exactly representable, as are many other frequencies.
Frequencies that cannot be represented exactly must be rounded, but the resulting error is expected to be negligible in
practice at the relatively low instruction rates used by CHIP-8 interpreters.

Using a similar `Duration` has probably a negligible impact on performance in any modern system.

## Alternatives considered

- Make `Interpreter` a template over its timing representation.
    - This would allow different representations or resolutions to be selected by users of the interpreter.
    - It would also add type-level complexity and increase the number of configurations to support, without a current
      need for that flexibility.
- Use more complex timing representations.
    - This would allow different representations or resolutions to be selected by users of the interpreter.
      However, it would also add type-level complexity and increase the number of configurations to support, without a
      current need for that flexibility.
- Use a fixed duration with a different clock ratio.
    - A coarser ratio could make some frequencies less accurate, while a finer ratio would increase the range of exact
      frequencies at the cost of a larger tick count for a given duration.
    - The 3 GHz ratio is a practical compromise: it represents 60 Hz exactly and provides fine resolution for other
      frequencies of interest.

## Consequences

- Instruction timing uses one consistent duration type throughout the interpreter.
- The 60 Hz CHIP-8 timer interval and many other frequencies can be represented exactly.
- Frequencies that do not map to an integer number of duration ticks require rounding; their timing error should be
  negligible for typical CHIP-8 interpreter rates.
- The interpreter is less configurable than a templated design, but its timing API and implementation remain simpler.