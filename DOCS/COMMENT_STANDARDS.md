Commenting Standards

This document defines how comments are written across this repository.
Comments are part of the engineering discipline and are treated as first-class artifacts.

1. Plain Language

Comments must be written in clear, plain language.

Do not use shorthand.

Do not use unexplained acronyms.

Do not rely on implied context.

Do not assume prior familiarity with the system.

If a reader must “decode” a comment, the comment has failed.

2. Do Not Assume Skill Level

Comments must not assume the reader’s experience level.

Do not write comments that only make sense to senior engineers.

Do not write comments that condescend to junior engineers.

Write as if the reader is intelligent but unfamiliar with this system.

Clarity is prioritized over brevity.

3. Explain Intent, Not Just Structure

A comment should explain:

Why something exists.

What design constraint influenced it.

What tradeoff was chosen.

What problem it prevents.

Do not restate what the code already says.

Bad:

// Loop through nodes
for (const node of nodes) { ... }


Good:

// We iterate in insertion order because graph evaluation
// must remain deterministic across runs.
for (const node of nodes) { ... }

4. Comment Non-Obvious Code

If code is not immediately obvious, it deserves a comment.

Examples:

Nontrivial math

Serialization quirks

Cross-package dependency decisions

Performance optimizations

Safety guards

Ordering requirements

If a section required research or careful reasoning to implement, it must explain that reasoning.

5. Document Design Decisions

When a design choice is made between alternatives, the chosen path must be explained.

Example:

// We prepend the header rather than inserting after imports
// because license headers conventionally appear at the top
// and this approach avoids parsing complexity.


Future contributors should not need to rediscover why a decision was made.

6. Avoid Commenting Universal Conventions

Globally universal conventions do not belong in inline comments.

Do not explain:

camelCase naming

PascalCase naming

file extensions

common language syntax

These belong in:

README

Architecture documentation

Repository standards

Inline comments must focus on intent and reasoning.

7. Keep Comments Accurate

Outdated comments are worse than no comments.

If code changes invalidate a comment, update the comment in the same commit.

8. Prefer Block Comments for Design Explanations

For files or complex sections, use structured block comments at the top of the file or section to describe:

Purpose

Design intent

Constraints

Non-obvious behavior

Avoid scattering fragmented explanations across multiple small inline comments.

9. Comments Do Not Replace Good Naming

If a variable, function, or type requires a comment to explain what it is, the name should be improved first.

Comments clarify intent.
Names clarify meaning.

Summary

A good comment:

Is written in plain language.

Explains intent and reasoning.

Assumes intelligence, not familiarity.

Documents non-obvious decisions.

Remains accurate over time.

Comments are part of the architecture. Treat them accordingly.


10. Embedded and Hardware-Specific Comments

When writing code for embedded or hardware-adjacent systems, comments must also cover:

Timing assumptions (e.g. debounce thresholds and why they were chosen).

Electrical assumptions (e.g. board-level signal inversion, pull-up resistors, wiring constraints).

Sensor quirks (e.g. analog output polarity, expected voltage ranges, known noise behavior).

State-machine behavior and transitions.

These details are not recoverable from code alone and must be documented inline where they apply.
