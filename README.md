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
