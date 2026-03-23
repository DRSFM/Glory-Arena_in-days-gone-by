# Handoff

## Current Snapshot

- The project is a manually written C++ battle prototype.
- Existing source files are small and readable.
- The project now supports a minimal round-based team battle that runs until victory or defeat.
- The project now has a first-pass class identity layer driven by MP, active skills, and simple passives.
- The next planned expansion is native 2D visualization, but the project is still in planning rather than implementation for that route.
- Visualization prep has now chosen a local `vendor/` dependency strategy and a bundled-font strategy.
- The project now already contains vendored raylib sources and a Chinese-capable font asset for the future window prototype.
- The project now has a first read-only raylib window executable that can open natively on this machine.

## Recently Completed

- Added project-level documentation and working rules.
- Started aligning the project with the workspace-wide collaboration conventions.
- Repaired source-level compile blockers and confirmed clean MSVC recompilation.
- Replaced the one-shot scripted attack sample with a team-vs-team combat loop in `main.cpp`.
- Put the active build output under `.build/GloryArena.exe`.
- Added first-pass role behaviors: warrior heavy slash and damage reduction, mage fireball with mana recovery, succubus drain attack, monster feral bite, and boss abyss strike.
- Chose the native 2D small-window route for future visualization work and recorded the plan in docs.
- Added concrete setup decisions for visualization dependencies and fonts.
- Downloaded official raylib sources into `vendor/raylib/`.
- Downloaded `NotoSansCJKsc-Regular.otf` into `assets/fonts/`.
- Added `tools/build-raylib-lib.ps1` and verified that it builds the official raylib static library through MSBuild on this machine.
- Added `visual_main.cpp` as the first minimal window entry point.
- Added `tools/build-raylib-window.cmd` and verified `.build/GloryArenaWindow.exe` compiles and launches.

## Open Work

- Decide whether the first visual milestone should remain auto-battle or immediately support manual player choice.
- Decide whether `.stale-build/` should be deleted later once Windows releases old file handles.
- Decide whether to keep target selection automatic or expose it to player input.
- Decide whether vendored raylib should be trimmed before the first real project commit.
- Decide whether the first interactive window milestone should show live combat playback or just live status snapshots.

## Risks And Unknowns

- `cl.exe` is still not in PATH, so future builds must continue through a VS build environment script unless PATH is configured.
- Existing binary artifacts may not match future source changes once the code is updated.

## Recommended Next Steps

1. Replace static sample UI data in `visual_main.cpp` with real battle-state structures
2. Decide the first interactive input: target choice or skill choice
3. Prepare the initial GitHub repo and first clean commit boundary
