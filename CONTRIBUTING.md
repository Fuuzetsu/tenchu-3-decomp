# Contributing

The target is the retail Xbox executable identified in [SOURCES.md](SOURCES.md).
A useful change might clarify an inferred field, document a call site,
exercise a game routine on the host or improve the build tools.

## Working on a function

1. Search [the link map](config/symbols.txt) for the Xbox virtual address
   or compiler symbol. For example, `002b1700` points to
   [missionScore](src/results/score.cpp). Source paths in the map are
   relative to `src/`.
2. Read the callers and the [source review](docs/HUMANISATION.md).
   Explain the evidence for new names and types. Keep an offset or a
   neutral name where the purpose is uncertain.
3. Update the map if a symbol changes. Keep shared layouts in
   [include/](include) consistent across translation units. Preserve
   matching C++ and describe unusual compiler constraints near the code.
4. Include the affected addresses and the checks you ran in the change
   description. For a behavior change in the tools or a newly understood
   edge case, add a small example under [tools/tests](tools/tests).

Keep Xbox SDK and third-party implementations outside the reconstruction.
Use declarations for calls across that boundary. See
[the coverage breakdown](docs/BOUNDARIES.md) for how the build handles
those regions.

## Checking a change

On x86-64 Linux with Nix, run these from the repository root.
Neither command needs any game files.

```sh
./dev.sh ./Build test
./dev.sh ./Build check-sources
```

The first runs Python tests, C++ host tests and Ruff. Tests that need
a retail file skip when it is absent. The second recompiles the source
and checks the relocated bytes and storage layout. If the digest changes,
locate the difference with the retail build before updating any reference
values.

After [importing your copy](README.md#build-and-verify), a single-file
comparison can give faster feedback. Then run the full comparison and
repeat the tests with the retail file present.

```sh
./dev.sh ./Build check results/score.cpp
./dev.sh ./Build check-all
./dev.sh ./Build test
```

See the [verification guide](docs/VERIFICATION.md) for the call audit
and optional disc checks. When reporting a failure, include the failing
command, commit, input hash and a short diagnostic. Keep executables,
images, extracted assets, SDK files and local dumps private.

## Checking a release

Use a full Git checkout. Review the staged diff, including any new files.
The publication check inspects the index and can also inspect every
reachable revision. The CI workflow runs the history checks and publishes
only the objdiff progress report as a build artifact.

```sh
git diff --cached --check
./dev.sh python3 tools/check_publication.py --history
./dev.sh gitleaks git . --log-opts=--all --redact --no-banner
./dev.sh actionlint
```

After committing and testing the intended revision, package it locally.

```sh
./dev.sh python3 tools/package_source.py
cd .build/release
sha256sum -c "tenchu-3-decomp-$(git rev-parse HEAD | cut -c1-12).tar.gz.sha256"
```

The packager repeats the history and secret scans and uses `git archive`
on `HEAD`. Staged changes, working files and Git history stay out of the
tarball. Test the [quick start](README.md#build-and-verify) in a fresh
extraction before distribution. The packager creates no tags or uploads.
