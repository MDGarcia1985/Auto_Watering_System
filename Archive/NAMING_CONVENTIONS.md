# Naming Conventions

## General

- Use `PascalCase` for classes and structs.
- Use `camelCase` for functions and local variables.
- Use trailing underscores for private member variables.
- Use `UPPER_SNAKE_CASE` for fixed pin assignments and compile-time constants in sketch wiring code.

## File Names

- Match file names to the primary class they contain.
- Keep header and source names aligned, such as `ValveActuator.h` and `ValveActuator.cpp`.

## Arduino-Specific Notes

- Prefer names that reflect hardware purpose rather than raw component type.
- Use explicit names for timing values, such as `bootDelayMs` or `cooldownMs`.
- Name booleans so they read clearly in conditions, such as `activeLow` or `dryWhenGreaterOrEqual`.
