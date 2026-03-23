# Module Map

## Root

- [README.md](F:/vscode代码/codex代码实验/Glory%20Arena/README.md): human-readable overview of the subproject
- [AGENTS.md](F:/vscode代码/codex代码实验/Glory%20Arena/AGENTS.md): working rules for this C++ prototype
- [main.cpp](F:/vscode代码/codex代码实验/Glory%20Arena/main.cpp): minimal runner and current round-based battle scenario
- [visual_main.cpp](F:/vscode代码/codex代码实验/Glory%20Arena/visual_main.cpp): first read-only raylib battle window prototype
- [character.h](F:/vscode代码/codex代码实验/Glory%20Arena/character.h): class declarations
- [character.cpp](F:/vscode代码/codex代码实验/Glory%20Arena/character.cpp): behavior implementations

## Docs

- [project-memory.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/project-memory.md): durable decisions and constraints
- [handoff.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/handoff.md): current transfer note
- [module-map.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/module-map.md): structure map
- [visualization-plan.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/visualization-plan.md): execution plan for the native 2D window route
- [visualization-setup.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/visualization-setup.md): concrete dependency and font setup decisions for the visualization route
- [0001-build-and-structure.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/adr/0001-build-and-structure.md): first ADR
- [0002-native-2d-visualization-route.md](F:/vscode代码/codex代码实验/Glory%20Arena/docs/adr/0002-native-2d-visualization-route.md): accepted visualization route

## Support Directories

- `vendor/raylib/`: vendored upstream raylib source tree for the native 2D route
- `assets/fonts/`: bundled font assets for Chinese-capable UI text
- `tools/build-raylib-lib.ps1`: sanitized MSBuild entry point for building the vendored raylib static library
- `tools/build-raylib-window.cmd`: build entry point for the minimal raylib window executable

## Responsibility Boundaries

- `main.cpp` should stay small and act as a scenario runner.
- `main.cpp` can host the smallest playable combat loop, but should not grow into a full game system file.
- `character.h` defines the combat model surface.
- `character.cpp` contains the combat behavior details.
- `docs/` records project context instead of overloading the code with narrative comments.
