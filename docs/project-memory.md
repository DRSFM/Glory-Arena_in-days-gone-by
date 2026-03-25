# Project Memory

## Purpose

This file stores durable knowledge for the `Glory Arena` subproject.

## Current Status

- `Glory Arena` is a small C++ console combat prototype.
- The core gameplay model is built around a `fighter` base class and derived combat roles.
- The project currently favors simplicity over abstraction depth.

## Stable Decisions

- Keep the project as a lightweight prototype unless a larger redesign is explicitly chosen.
- Keep declarations in `character.h` and implementations in `character.cpp`.
- Use small runnable battle scenarios in `main.cpp` to validate behavior quickly.
- Use `main.cpp` as the place for the smallest playable combat loop before introducing larger systems.
- The first version of class identity should stay simple: one active skill and one passive flavor per role, resolved automatically before adding player choice menus.
- The chosen visualization direction is a native 2D window route, with `raylib` as the planned first implementation path.
- `Glory Arena` is maintained as an independent Git repository inside the workspace and now tracks `origin/main` at `https://github.com/DRSFM/Glory-Arena_in-days-gone-by.git`.
- Chinese UI text should be treated as a first-class requirement during visualization, not as a late polish task.
- The preferred raylib integration strategy is project-local vendoring under `vendor/`, not reliance on a machine-wide global setup.
- The preferred font strategy is a bundled Chinese-capable font asset under `assets/fonts/`.
- For raylib UI text, the loaded glyph seed must cover every Chinese string actually drawn on screen, otherwise missing glyphs appear as placeholder characters.
- For this UI style, custom fonts should be loaded at a larger base size and switched to bilinear filtering; the default point-filtered atlas looks too rough for dense Chinese text.
- The first interactive window milestone uses keyboard-first controls: direction keys move selection, Enter confirms, and Backspace returns from target selection.
- The first browser-playable milestone lives in the workspace React app at route `/glory-arena`, while the native window path remains available for local prototype verification.
- Battle copy should keep the same playful in-character tone across browser and native window modes; browser UI feedback can use small, readable animations without turning combat into a noisy effects demo.
- The current browser milestone is driven by a minimal battle event queue rather than instant state jumps, so turn playback, hit feedback, and future combat animation should continue to hang off events instead of ad-hoc timers.
- The first browser character-visual milestone uses lightweight portrait-card placeholders instead of full illustrations; visual clarity should come before detailed art production.
- The browser combat UI now treats the fight space as a stage layout: heroes on the left, enemies on the right, and central effect feedback in the middle. Further browser-side combat visuals should extend that stage instead of falling back to generic dashboard cards.
- The vendored `raylib` source is now present under `vendor/raylib/`.
- The first Chinese-capable font asset is now present under `assets/fonts/NotoSansCJKsc-Regular.otf`.
- On this machine, building raylib through the official VS2022 project requires sanitizing duplicate `Path/PATH` environment variables before calling `MSBuild`.
- GitHub pushes for this repository depend on Git Credential Manager authentication being configured on the local machine.

## Shared Preferences

- Prefer small, understandable combat rules over premature system complexity.
- Fix compile and structure issues before adding more gameplay surface area.
- Keep battle logs easy to read in the console.
- Grow gameplay by closing one loop at a time: battle flow first, then choices, then richer mechanics.
- Keep skill text playful and in-character instead of turning combat logs into dry spreadsheet output.

## Known Constraints

- A working MSVC Build Tools installation exists on this machine, but `cl.exe` is not available in PATH by default.
- Clean recompilation works when the build environment is initialized through `vcvars64.bat`.
- VS Code build configuration still expects `cl.exe` in a configured local environment.

## Update Rules

Add only durable information here:

- stable architecture decisions
- build constraints
- gameplay model assumptions
- recurring pitfalls
