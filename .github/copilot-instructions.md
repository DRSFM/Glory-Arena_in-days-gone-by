# Copilot Instructions: Glory Arena (C++)

## Big Picture
- Core domain is in `character.h`: base `fighter` and derived placeholders (`warrior`, `mage`, `succubus`, `monster`, `boss`).
- `fighter` encapsulates state: `name`, `hp`, `sex`, `fund_power`, `mp`, `Multiplier`, `final_power`; behaviors: `attack(fighter&)`, `takedamage(double)`, `isdead()`.
- `character.cpp` already implements constructor logs, default damage flow, and several role-specific attack messages.
- `main.cpp` is a minimal runner that creates a few roles and executes a short combat sequence.
- Design intent suggests runtime polymorphism via `virtual` methods to let each subclass define its own `attack()` behavior.

## Conventions & Patterns
- Keep public API stable: `fighter` ctor, virtual `attack(fighter&)`, `takedamage(double)`, `gethp()`, `getname()`, `isdead()`.
- Preserve printing style and language from constructor (Chinese messages) to keep UX consistent.
- Use existing includes and style (`#include <iostream>`, `#include <string>`, `using namespace std`), unless a refactor is explicitly requested.
- `Sex` drives personalized logs in the constructor; respect existing messages and enum values.
- Computation fields are present but unused: prefer deriving damage from existing state rather than introducing new globals.

## Implementation Guidance (Discoverable from Code)
- `takedamage(double damage)`: decrement `hp`; ensure `hp` does not go below 0; `isdead()` returns true when `hp <= 0`. Example pattern: apply damage, clamp to 0, optionally print a concise log.
- `attack(fighter &Character)`: perform damage computation using available fields (e.g., `fund_power`, `Multiplier`, `final_power`), then call `Character.takedamage(...)`. Avoid changing the method signature.
- Subclasses in `character.h` are declared; add their constructors and `attack()` overrides in `character.cpp` without altering base interfaces.
- Keep cross-entity interactions simple: compute damage in the attacker, apply via `takedamage()` on the target, then query `isdead()`.

## Build & Run (Windows)
- Compile and run locally:
  - `g++ -std=c++17 -Wall -Wextra -O2 main.cpp character.cpp -o GloryArena.exe`
  - `.\GloryArena.exe`
- If adding more files, include them in the compile line to avoid missing references.

## Debug & Logging
- Place breakpoints in `character.cpp` inside `attack()` and `takedamage()`.
- Use `cout` for lightweight logs; follow the existing Chinese log style when appropriate.

## Suggested Minimal Runner
- Keep `main.cpp` as a tiny harness that instantiates a few subclasses and exercises `attack()`; keep it minimal to validate behavior quickly.

## PR & Change Strategy
- Prefer minimal diffs; do not change public method signatures.
- Implement behaviors close to where state lives (compute damage in attacker; apply with `takedamage()` on target).
- Reference key files in discussions: `character.h`, `character.cpp`, `main.cpp`.
