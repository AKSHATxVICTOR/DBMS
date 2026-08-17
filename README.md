# PlainDB

PlainDB is a C++20 educational DBMS with a deterministic, context-aware English-like query language, inferred schemas, custom persistence, indexing, and basic recovery.

The starter repository currently provides the project contract, module layout, contextual REPL foundation, value model, CMake build, and a context test. The parser and engine are deliberately the next milestone—not fake implementations hidden behind the CLI.

## Build

### Windows PowerShell

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\build\Debug\plaindb.exe
```

With a single-config generator such as Ninja:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
.\build\plaindb.exe
```

## Start here in Codex

Ask Codex:

```text
Read AGENTS.md, docs/PROJECT_CONTEXT.md, and docs/LANGUAGE.md completely.
Implement only Phase 1, starting with lexer tokens and typed AST commands.
Before editing, show the exact first milestone and acceptance tests. Keep the frozen scope unchanged.
```

## Current scaffold behavior

```text
plaindb> -help
plaindb> ..
plaindb> exit
```

Other input is acknowledged as pending parser implementation.

## Documentation

- `AGENTS.md`: mandatory instructions for coding agents.
- `docs/PROJECT_CONTEXT.md`: frozen scope, architecture, phases, and acceptance criteria.
- `docs/LANGUAGE.md`: initial command contract.
- `docs/STORAGE_FORMAT.md`: persistence-format constraints.

