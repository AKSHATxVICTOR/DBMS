# PlainDB Storage Format

The persistent format is not implemented in the starter scaffold.

Target rules:

- Fixed page size: 4096 bytes.
- Fixed-width persisted integers.
- Explicit serialization; never dump native C++ structs.
- Each file starts with magic bytes and a format version.
- Variable-length records use a slotted-page layout.
- Record identity is `(page_id, slot_id)`.
- Records include their schema version.
- Every future byte-level decision must be recorded here before being treated as stable.

