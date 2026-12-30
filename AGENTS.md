# Ragnarok DS

Matching decompilation of Ragnarok DS (USA), built with ds-decomp (`dsd`), mwccarm, Ninja and objdiff. Read README.md, docs/build_system.md and docs/decompiling.md before changing code, the build or `config/`.

- Keep the ROM, extracted files, disassembly, delinked objects, compilers and the secure area key out of Git. They belong in the ignored paths under `extract/`, `build/` and `tools/mwccarm/`.
- Verify every change with `ninja`, which checks all modules, all symbols and the whole ROM. Mark a file `complete` only when that passes. A match in objdiff alone, or a comparison that masks relocations, is not enough.
- Never patch original bytes into build outputs, and do not replace `dsd` with a custom splitter. The only exceptions are bytes that no source can explain: `config/usa/script_padding.json`, the uninitialized bytes in unused gaps of the data tables, and the filler between the BIOS calls in `libs/NitroSDK/libraries/syscall/asm/secure.s`. Do not add anything else.
- Names need evidence. RTTI, matched library code and script binding names are facts, and docs/provenance.md records how they were obtained. Keep `func_<address>` for anything else until its purpose is clear, and mark guesses as guesses in the docs.
- `config/usa/` is hand-edited after the initial analysis. Do not run `dsd init` over it.
- Use the Python virtual environment in `.venv`.
- The repository is public. Do not commit personal details, local paths or files extracted from the ROM. Decompiled source, including the Lua scripts in `script/`, belongs in it.
