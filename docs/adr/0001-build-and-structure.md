# ADR 0001: Build And Structure Baseline

## Status

Accepted

## Context

`Glory Arena` is a very small hand-written C++ prototype. It needs a clear baseline so future changes do not accidentally turn it into a mess.

## Decision

- Keep the project small and file-local for now.
- Treat `main.cpp` as a scenario runner, not as a place for core combat logic.
- Keep class declarations in `character.h` and definitions in `character.cpp`.
- Fix source-level compile issues before expanding gameplay systems.

## Consequences

- The project remains easy to read.
- New gameplay features should extend the current class model carefully.
- Build verification depends on having a working compiler environment outside this terminal if PATH is not configured.
