# PlainDB Project Context

## Project identity

**PlainDB** is a local DBMS with a context-aware controlled-English query language and automatic schema inference. It is a final-year systems project and a placement portfolio project.

The project must demonstrate actual DBMS internals: parsing, typed commands, catalog management, record serialization, page-based persistence, indexing, transactions, recovery, tests, and benchmarks. It must not become a CLI wrapper over JSON or an existing database.

## Problem statement

Traditional relational systems require explicit schemas and rigid SQL syntax. PlainDB explores a deterministic, English-like interface that reduces schema declarations while retaining type safety, persistence, indexing, and basic recovery.

PlainDB is not free-form natural language. Every accepted command belongs to a documented grammar.

## Frozen product scope

### Included

- Interactive C++ CLI/REPL.
- Root, database, and table contexts.
- Context-aware prompt, `..`, `-help`, and `exit`.
- Database and table creation, listing, connection, description, renaming, and deletion.
- Insert, projection, filtering, sorting, limiting, counting, update, and deletion.
- Comma-separated `column = value` assignments with unquoted text.
- Inferred null, boolean, integer, decimal, `DD-MM-YYYY` date, and text values.
- Unknown columns that lock to the first non-null inferred type.
- Missing columns that logically return null.
- Lazy schema evolution.
- Custom binary serialization and 4 KiB slotted pages.
- One persistent hash index for equality lookup.
- Planner choice between sequential scan and indexed equality lookup.
- Basic `begin`, `commit`, and `rollback`.
- Append-only recovery log and startup recovery.
- Automated tests and scan-versus-index benchmarks.

### Excluded

- GUI, web UI, mobile application, cloud platform, or network server.
- AI/LLM interpretation or unrestricted natural language.
- Multiple simultaneous users, access control, or advanced isolation levels.
- Joins, foreign keys, nested queries, triggers, views, stored procedures, or SQL compatibility.
- Distributed nodes, replication, sharding, and multiple index algorithms.
- Production-readiness claims.

## Context model

```text
plaindb>                         root
plaindb>company>                 database
plaindb>company>employees>       table
```

- At root, `show` lists databases and `connect company` enters a database.
- In a database, `show` lists tables and `connect employees` enters a table.
- In a table, `show` lists records and `connect projects` switches to another table in the same database.
- `..` moves upward by one level.
- A database change requires returning to root.
- `-help` displays only commands valid in the current context.

## Defining language examples

```text
plaindb> create db company
plaindb> connect company
plaindb>company> create table employees
plaindb>company> connect employees
plaindb>company>employees> insert name = akshat kumar sinha, age = 18, joined = 17-08-2026
plaindb>company>employees> show name, age where age is at least 18
plaindb>company>employees> add salary = 50000 where name = akshat kumar sinha
plaindb>company>employees> change salary = 60000 where name = akshat kumar sinha
```

`add salary = 50000 where ...` creates `salary` only when it does not exist, infers its type, populates matching records, and leaves it logically null for other records. If the column exists, the engine instructs the user to use `change`.

## Type inference rules

Inference order:

```text
null -> boolean -> integer -> decimal -> date -> text
```

- A new column begins as `Unknown`.
- Null never locks a column's type.
- The first non-null value locks the inferred type.
- Integer-to-decimal promotion may be supported deliberately; arbitrary coercion is forbidden.
- Dates are accepted as `DD-MM-YYYY` and stored in a sortable internal form.
- Missing fields are logically null and need not be physically added to old records.

## Target architecture

```text
CLI/Context -> Lexer -> Parser/AST -> Planner -> Executor
                                              -> Catalog
                                              -> Index manager
                                              -> Storage engine -> page files
                                              -> Transaction manager -> log
```

The storage engine eventually uses 4 KiB slotted pages. A record ID is `(page_id, slot_id)`. Records retain a schema version so older records can be presented using the latest logical schema.

## Delivery phases

### Phase 1 — Language and in-memory POC

- Contextual REPL and help.
- Lexer, recursive-descent parser, typed AST.
- In-memory databases, tables, schemas, and records.
- CRUD, simple `and` filters, sorting, limit, count, and type inference.

Acceptance: the full create/connect/insert/query/update/delete flow works during one process, with parser and executor tests.

### Phase 2 — Persistence

- Persist catalogs, schemas, and records using explicit binary serialization.
- Reload identical logical data after restart.

Acceptance: restart tests recover databases, schemas, inferred types, and records exactly.

### Phase 3 — Page storage

- 4 KiB pages, slotted layout, record IDs, free-space tracking, and slot reuse.

Acceptance: thousands of variable-sized records span multiple pages and survive updates, deletes, and restart.

### Phase 4 — Schema evolution

- Schema versions; add, rename, remove, and retype operations; lazy nulls.

Acceptance: old and new record versions produce the latest logical table shape without rewriting all unaffected records.

### Phase 5 — Index and planner

- Persistent hash index, equality lookup, scan fallback, `explain`, and benchmark.

Acceptance: results match sequential scanning and indexed equality queries show measurable improvement.

### Phase 6 — Transactions and recovery

- Single active transaction, commit, rollback, append-only log, and recovery.

Acceptance: committed work survives forced termination and incomplete work is not exposed after recovery.

### Phase 7 — Submission packaging

- Language, architecture, storage, testing, benchmark, limitations, demo, report, and presentation documentation.

## Definition of done

PlainDB v1 is complete only when documented commands work, data survives restart, lazy schema inference is correct, the persistent index matches scan results, transactions recover correctly, tests pass, and the documentation matches actual behavior.

