# AGENTS.md

## Constitutional Rules

1. Preserve the project as a small C++ combat prototype unless a broader redesign is explicitly requested.
2. Prefer minimal diffs that keep the public class model recognizable: `fighter`, `warrior`, `mage`, `succubus`, `monster`, `boss`.
3. Verify behavior by compiling or running the smallest possible scenario when the toolchain allows it.
4. Keep combat logs readable and consistent with the existing lightweight console style.
5. Document durable project decisions in `docs/` instead of burying them in code comments.

## Mode Selection

1. Direct Execution Mode
- Use for small combat logic fixes, constructor/attack tweaks, header fixes, and build cleanup.

2. Plan Mode
- Use before changing inheritance structure, adding new gameplay systems, introducing inventory/equipment/state machines, or splitting the project into more files.

## C++ Project Rules

1. Keep declarations in `character.h` and implementations in `character.cpp`.
2. Prefer fixing compile blockers before expanding gameplay.
3. Avoid introducing unnecessary templates, macros, or global state for this prototype.
4. Keep runtime polymorphism straightforward: attacker computes damage, target receives damage.

## Delivery Standard

Every completed task should report:

1. What changed
2. Why it changed
3. How it was validated
4. What remains unverified or intentionally deferred
