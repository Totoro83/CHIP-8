# ADR-0001: Separate Interpreter Core into a Static Library

## Date

2026-12-02

## Status

Implemented

## Context

The project can be logically partitioned into various components. Splitting it introduces some complexity, as it
requires defining their responsibilities and dependencies. However, it also improves modularity and maintainability,
and could allow the components to be reused in other projects I may write later.

Deciding now how to partition the project, even at a high level, will help reduce these costs.

## Decision

Make one static library for the interpreter core and one for the frontend. Further partitions may be introduced as
needed.

## Alternatives considered

- The project could be split into more libraries.
    - For example, architectures such as MVP or MVVM could also separate the view from the presenter (or view model).
      This would introduce unnecessary complexity at this stage, as I don't know how large the presenter or view model
      would be, or whether I want to adopt with either architecture.
    - Even if I choose to follow a similar architecture, depending on the size of the presenter or view model, it might
      be better to keep them in the same library and separate them only logically.
- The project could remain in a single library, with no partitions.
    - This does not seem like a bad idea; in fact, the project is small enough. But the separation between the
      interpreter and the rest is so natural and clear that it seems ideal to keep them separate.
    - I could decide to have different interfaces (for example for WebAssembly), and in that case it could be useful to
      have interchangeable frontends. At the moment it is hard to say if I would need multiple frontends for this
      purpose, though, so this is a weaker argument at this stage.
- The library could be dynamic instead of static.
    - I don't think this is necessary: users will probably have only one frontend installed, and static libraries are
      slightly simpler to distribute.
    - Switching later should be relatively straightforward if needed.

## Consequences

- The frontend can't access implementation details of the interpreter core.
- The interpreter core can be built and tested independently, if needed.
- Clear interfaces between the interpreter core and the frontend must be maintained.
    - This introduces some complexity of their interaction.
    - It also improves modularity and separation of concerns.
- Additional build configuration is required.