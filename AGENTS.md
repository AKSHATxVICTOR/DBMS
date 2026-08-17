# PlainDB Codex Instructions

Read `docs/PROJECT_CONTEXT.md` before making architectural or language changes.

## Non-negotiable rules

- PlainDB is a local, single-user educational DBMS written in C++20.
- Build the database engine; do not use SQLite, MySQL, PostgreSQL, MongoDB, an ORM, or another DBMS as storage.
- The public interface is a deterministic controlled-English CLI, not unrestricted natural language and not an AI interface.
- Preserve the three contexts: root, database, and table.
- `..` moves up one context and `-help` is context-sensitive.
- Keep commands backward compatible with `docs/LANGUAGE.md`.
- Prefer correctness, tests, and understandable systems code over premature optimization.
- Do not add GUI, web, cloud, distributed, multi-user, networking, joins, replication, sharding, or LLM features.
- Do not implement a later phase until the current phase acceptance criteria pass.
- Use `apply_patch` for source edits and never replace unrelated user changes.

## Engineering conventions

- Use C++20, CMake, RAII, value semantics, smart pointers only where ownership requires them, and fixed-width integers for persisted data.
- Keep parsing, execution, catalog, storage, indexing, and transactions in separate modules.
- Parsed input must become typed command/AST objects; do not build the engine around a long string-comparison chain.
- Never write native structs directly to disk. Serialize fields explicitly with documented byte order and lengths.
- Every persisted format change must update `docs/STORAGE_FORMAT.md`.
- Every new command requires parser tests and at least one execution test.
- Error messages must state what failed and show the valid command form when useful.

## Immediate milestone

Complete Phase 1 from `docs/PROJECT_CONTEXT.md`: contextual REPL, lexer, parser, AST, in-memory catalog/records, CRUD, filtering, and type inference.

