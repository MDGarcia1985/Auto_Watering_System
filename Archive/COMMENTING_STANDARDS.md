# Commenting Standards

## Purpose

Comments should explain intent, constraints, and hardware-specific behavior when the code alone is not enough.

## Guidelines

- Prefer self-explanatory names over excessive inline comments.
- Use comments to document why a decision was made, not to restate obvious code.
- Keep comments accurate when behavior changes.
- Call out timing assumptions, electrical assumptions, and sensor quirks explicitly.
- Use short block comments above non-obvious logic instead of trailing comment clutter.

## Good Uses

- Explaining debounce thresholds and why they were chosen.
- Describing board-level signal inversion, pull-ups, or wiring constraints.
- Documenting state-machine behavior and transitions.

## Avoid

- Commenting every line of straightforward code.
- Leaving stale TODOs without context.
- Using comments to compensate for vague naming.
