# Tenchu: Return from Darkness (Xbox)

Work in progress on a matching decompilation of the game code in the
Xbox release, title ID `41560026`. The [work log](PLAN.md) tracks recovery,
review and open questions. The disc, executable and generated files stay local.

## Development

Use x86-64 Linux with Nix flakes. The shell supplies Python, Capstone, Ruff
and a pinned Visual C++ 7.1 compiler running through wibo. See
[SOURCES.md](SOURCES.md) for the compiler and disc revisions.

```sh
./dev.sh python3 tools/extract.py '/path/to/Tenchu - Return From Darkness.iso'
./dev.sh ./Build test
```

The importer also accepts a standalone `default.xbe`. It verifies the retail
hash before writing `discs/xbox/default.xbe`. Other game releases, including
the prototype, are outside this build.

## Verification

```sh
./dev.sh ./Build check-all
./dev.sh ./Build check draw/queue.cpp  # single-unit check with differences
```

Each run recompiles the selected source files. The build maps i386 COFF
sections at the addresses in [config/symbols.txt](config/symbols.txt),
applies absolute and relative relocations and compares every byte, including
embedded switch tables. Shared constants must agree in each object. BSS
contributes layout only. The full build preserves all unowned bytes, writes
`.build/default.xbe` and checks the complete SHA-256. The number of matched
source functions measures recovery. An identical rebuilt executable alone
does not establish completeness.

[Source review](docs/HUMANISATION.md) records evidence, remaining unknowns
and target-specific source forms.
