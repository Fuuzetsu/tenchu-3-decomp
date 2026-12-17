# What the Xbox build reconstructs

The retail file is 5,251,072 bytes. The reconstruction keeps the original
container and platform code. It requires the same revision of default.xbe
for every full comparison. No SDK or third-party implementation is rebuilt.

| File contents | Bytes | Verification |
| --- | ---: | --- |
| Game instructions | 2,956,680 | 5,899 reviewed function bodies |
| Embedded tables | 53,995 | Relocated with their functions |
| Generated functions | 2,863 | 109 compiler-generated entries |
| Initialized data | 721,512 | 7,331 distinct contributions |
| Exception handling | 2,732 | 1,156 cleanup code and 1,576 table bytes |
| Alignment and zero fill | 54,221 | Regenerated from layout |
| Warning texture | 131,200 | Rebuilt 128-byte header and 131,072 original compressed bytes |
| Other original spans | 1,327,869 | Container, imports, platform, runtime and library regions |

The compiler and shader assembler supply 3,737,782 file bytes. The
[linker](../tools/build.py) checks each contribution, including each
folded copy, but counts a shared address once. The
[coverage check](../tools/boundaries.py) constructs a template with
empty slots for the compiled contributions and texture. It regenerates
the alignment and rejects overlaps, unexpected contents in gaps and
unclassified functions. The final hash is a separate check.

## Ranges

Addresses below are virtual, hexadecimal, with exclusive ends. Some
boundaries are inferred. The first platform entry, section table, direct
calls, static references and compiler probes inform the classification.
There is no link map or debug file from the original developers.

| Region | Treatment |
| --- | --- |
| 11000–3041e4 | Function survey, including interleaved library functions |
| 3041e4–33a470 | Xbox libraries, runtime and voice engine |
| 33a470–33aba0 | Game and library exception handlers |
| 33aba0–33b47c | Compiler startup and shutdown functions and a terminal zero |
| 377358–3773e8 | Three room presets used by the game inside DSOUND |
| 401490–40c020 | Read-only game data with explicit library exclusions |
| 433fc4–434b8c | Exception metadata, including separate maps for folded handlers |
| 434ba0–4fbc30 | Initializer pointers, globals, warning texture and runtime exclusions |
| 500ef8–1bd1294 | Game region of zero-initialized storage |

The build leaves other sections and section tails intact. The exclusion
list identifies the interleaved library handlers, standard library
tables, error strings, type descriptors and CRT startup records.
The float at 4032ec has a reference at 315c0b in the platform region.
The one at 40a540 has eight references from pad normalization.
The next application globals after 1bd1290 are the framework's graphics
device and controller state.

## Storage and aliases

The 933 named zero-initialized objects occupy 23,480,766 bytes. No
bytes are stored in the file for them. Another 440,250 bytes in
56 spans are recorded with their neighbors in
[storage.txt](../config/storage.txt). The three largest spans are next to
the area queue and read tables. No direct reference establishes their
original types or partitioning. The remaining 164 small gaps total 548
bytes and may include alignment. Neither category gets source credit.

Three aliases label interior addresses. Ayame's charm events begin at
the third prayer record. The two layout selectors are at offsets 16 and
44 within missionStats. The full link also checks each absolute COFF
relocation against the gaps. The only displacements into gaps are one
element below effectWords, skyIndices and stageActors, from the indexed
expressions for the last command word, previous index and last actor.
The check is static. It does not prove every runtime index is in bounds.
