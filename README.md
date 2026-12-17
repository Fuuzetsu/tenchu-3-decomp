# Tenchu: Return from Darkness (Xbox)

A matching C++ decompilation of the retail Xbox release, title ID
`41560026`. **All 5,899 identified game functions match byte for byte**
and have been reviewed for readability. The project also includes source
for nine NV2A vertex programs.

The full build reconstructs `default.xbe` using your own copy of the game.
It retains the original Xbox platform and library code, executable headers
and compressed warning texture. The repository contains source, tools and
verification metadata. Game executables, disc images, extracted assets
and the Xbox SDK are excluded.

## Explore the source

| Start with | Where to look |
| --- | --- |
| Application and frame loop | [Entry point](src/system/main.cpp), [update](src/system/frame_update.cpp), [render](src/system/frame_render.cpp) |
| Players, enemies and missions | [Stage code](src/stage), [actor types](src/stage/actor_types.cpp), [enemy decisions](docs/HUMANISATION.md#enemy-combat-profiles) |
| Rendering and animation | [Draw queue](src/draw/queue.cpp), [models](src/model), [shaders](src/model/shaders) |
| Levels and collision | [Area tables](src/stage/area_tables.cpp), [collision](src/collision), [camera](src/camera) |
| Menus, saves and endings | [Title](src/title), [saving](src/save), [results](src/results) |
| Sound and cutscenes | [Audio](src/audio), [scene commands](src/stage/event_commands.cpp), [actor tracks](src/stage/event_track.cpp) |

To find a function by Xbox address, search [the link map](config/symbols.txt).
For example, `002b1700` gives the source path and compiler symbol for
the mission scoring routine. The [review notes](docs/HUMANISATION.md)
explain how names, types and behavior were inferred.

## Build and verify

Use x86-64 Linux with Nix installed. The wrapper loads the pinned
Visual C++ 7.1 compiler through wibo, Python, GCC and the test tools.
The first run downloads the build dependencies.

**Without game files**, compile and check the relocated source digest,
then run the host tests and build-tool checks.

```sh
./dev.sh ./Build check-sources
./dev.sh ./Build test
```

**With your own game**, import a game-partition XISO or the matching
standalone `default.xbe`. Replace the example path with your local file.

```sh
./dev.sh python3 tools/extract.py '/path/to/Tenchu - Return From Darkness.iso'
./dev.sh ./Build check-all
cmp discs/xbox/default.xbe .build/default.xbe
```

The importer and full build both check the same executable SHA-256.

```text
e7a2909056a56f38f857d9abb23724a10ae377b7dc39de3522ecac9e8915faef
```

This revision has an [XONLINE section digest discrepancy](SOURCES.md#research-inputs).
The rebuild preserves the input exactly, including that discrepancy.

The [verification guide](docs/VERIFICATION.md) covers individual files,
the function survey, optional disc checks and shader assembly.
See [SOURCES.md](SOURCES.md) for input revisions and tool provenance.

## Coverage

| Reviewed scope | Result |
| --- | ---: |
| Game functions | 5,899 of 5,899 |
| Instructions | 2,956,680 bytes |
| Embedded tables | 53,995 bytes |
| Initialized data | 721,512 bytes |
| Named zero-initialized storage | 23,480,766 bytes |
| Compiler-generated functions, counted separately | 109 |
| Library and framework functions excluded within the survey | 397 |
| Unclassified function starts | 0 |

Generate the objdiff v2 report with Python 3.10 or newer, without Nix
or game files.

```sh
python3 tools/progress.py --summary .build/progress/summary.md
```

The report at `.build/progress/report.json` reads the checked-in metadata.
Shared functions count once. The [boundary breakdown](docs/BOUNDARIES.md)
explains which bytes come from source and which remain in the original file.

Codex performed the reconstruction and source review. Some names, field
meanings and framework boundaries remain uncertain. Verification covers
byte comparisons and host tests. Xbox hardware and Xbox Live were not
tested. The PS2 release served only as comparison evidence.

See [project status](PLAN.md), [changes](CHANGELOG.md) and
[contributing](CONTRIBUTING.md).
