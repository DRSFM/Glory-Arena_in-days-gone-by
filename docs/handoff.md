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
- `Glory Arena` is now initialized as its own Git repository and has already pushed `main` to the standalone GitHub remote.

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
- Fixed the first known Chinese text rendering bug in the raylib window by generating the font glyph seed from the actual UI strings instead of a too-small handwritten subset.
- Added the first interactive window loop: keyboard skill selection, target selection, action confirmation, enemy retaliation, and restart-on-result support.
- Improved window text rendering by loading the Chinese UI font at a larger base size and switching the texture filter away from the default point sampling.
- Added the first browser-playable route in the React app at `/glory-arena`, with clickable skill selection, target selection, battle logs, and restart support while keeping native window mode intact.
- Re-aligned browser and native window battle copy toward the same playful character voice.
- Switched the browser battle route to a minimal event-queue playback model, so enemy turns, damage, healing, and result messages can be stepped through instead of snapping immediately.
- Added first-pass browser portrait-card placeholders and light animation feedback for acting, targeting, taking damage, healing, and log entry reveal.
- Extracted the browser-side battle state contract into a dedicated module so future event playback and cross-surface sync work has a clearer seam.
- Shifted the browser battle UI into a stage layout: hero models on the left, monster models on the right, and central effect feedback for the current attack beat.
- Initialized an independent Git repository inside `Glory Arena/`, set `origin` to `https://github.com/DRSFM/Glory-Arena_in-days-gone-by.git`, created the initial local commits, and pushed `main` to GitHub.

## Open Work

- Decide whether the first visual milestone should remain auto-battle or immediately support manual player choice.
- Decide whether `.stale-build/` should be deleted later once Windows releases old file handles.
- Decide whether to keep target selection automatic or expose it to player input.
- Decide whether vendored raylib should be trimmed after the repository is pushed and stable.
- Decide whether the first interactive window milestone should show live combat playback or just live status snapshots.
- Decide the post-push cleanup boundary before trimming vendored raylib or reorganizing repo contents.

## Risks And Unknowns

- `cl.exe` is still not in PATH, so future builds must continue through a VS build environment script unless PATH is configured.
- Existing binary artifacts may not match future source changes once the code is updated.
- Rebuilding the window executable while it is still open will fail with `LNK1168` until the running process exits.
- Future pushes on a fresh machine will require Git Credential Manager login before GitHub operations succeed.

## Recommended Next Steps

1. Decide whether the next browser visual step is richer portrait treatment, stronger hit timing, or more distinct role-specific attack effects
2. Decide how much of the browser event contract should be mirrored into native window mode next
3. Decide whether vendored raylib should be trimmed after the first successful remote snapshot
