# Build and verification guide

The [quick start](../README.md#build-and-verify) covers the required
environment and import step. This guide describes what each check verifies.

## Public source check

```sh
./dev.sh ./Build check-sources
```

This check compiles all 1,480 translation units with the same flags
and linker placements as the retail comparison. It resolves local
labels, cross-file references, embedded tables and shared cleanup
handlers. Every additional definition of a folded section has to match
its owner byte for byte. The test hashes the following record for
each distinct placement in increasing address order.

| Field | Encoding |
| --- | --- |
| Virtual address | Little-endian unsigned 32-bit integer |
| Size | Little-endian unsigned 32-bit integer |
| Payload | Relocated bytes, omitted for BSS |

The expected SHA-256 is
`23840cea70a34cadbe276ca780806fab7e91eea5d68d0520812851f310b63eb9`.
It covers 3,737,782 compiled bytes and the placement of 933 BSS objects.
The [retail fingerprint test](../tools/tests/test_sources.py) derives it
from the input file and symbol map independently of the compiler.
Original texture blocks, linker padding, preserved dependencies and XBE
headers are outside this digest. A full retail comparison covers them.

## Host and tool tests

```sh
./dev.sh ./Build test
```

Python tests that need the retail file skip until it has been
imported. The C++ tests run on the host with
simulated inputs. They cover controller polling, player status, text
layout, camera movement, stealth attacks, animation, frame order,
effect dispatch, collision and breakable props, among other systems.
The command also checks Python style and formatting with Ruff.

## Retail comparison

The importer verifies the retail hash before writing
`discs/xbox/default.xbe`. The prototype and other releases have
different layouts.

```sh
./dev.sh ./Build check-all
./dev.sh ./Build check draw/queue.cpp  # single-unit check with differences
```

Each run recompiles the selected source files. The build maps i386 COFF
sections at the addresses in [config/symbols.txt](../config/symbols.txt),
applies absolute and relative relocations and compares every byte, including
embedded switch tables. Shared constants and compiler-generated helpers
must agree in each object. A source path prefixed with `=` identifies
a contribution folded onto an existing one by the original linker. Both
must match independently and the span counts once.

The full build checks the inventory against the imported file, starts
with empty source and texture slots and regenerates alignment bytes.
It compares exception cleanup code and unwind records separately.
The BSS check validates object sizes and locations. The warning texture
rule builds its DDS header and checks the original compressed blocks by
SHA-256. The full build writes `.build/default.xbe` after checking its
SHA-256 against the retail revision.

## Model vertex programs

The nine vertex programs in [src/model/shaders](../src/model/shaders) are
assembled automatically for `./Build check model/shaders.cpp`. Each line
specifies one NV2A instruction slot. A vertical bar separates parallel
MAC and ILU operations. Both read before either writes. `imov` selects
the ILU move, and a paired ILU writes temporary results to r1. A plus
sign between destinations sends one result to a temporary and an output.
An output suffix such as `@r10` preserves the encoded temporary selector
when that write mask is empty. Constants use Xbox numbering, including
the viewport scale and offset at c-38 and c-37. The assembler writes
local initializer lists under `.build/shaders`.

## Function survey

```sh
./dev.sh ./Build survey
./dev.sh ./Build survey --audit-calls
./dev.sh ./Build survey --list 2b1390 2b17c0
./dev.sh ./Build survey --function 2b1700
./dev.sh ./Build survey --callers 2b1700
```

Addresses are hexadecimal. The survey reads the original XBE and the
link map. Run `check-all` to verify the source behind the counts.
The main survey covers aligned EBP and EBX frames up to the first
.XTLID entry. A second region contains generated initializers and
finalizers. The tool checks epilogues, strips alignment padding and
separates embedded tables from instructions. Each owned function must
cover an entire candidate. The direct-call audit checks that calls inside
these two regions land on known starts and groups the outside calls
by library and runtime. It also checks the platform exclusions for
direct calls into game code, unexpected callbacks and static references.
Framework ownership is inferred from the calls, data layout and
adjacent code. The audit cannot prove that the developers left every
framework helper unchanged.

[config/review.txt](../config/review.txt) records inclusive ranges of
function starts. The rows are mutually exclusive. A match awaiting
review appears in `matched` and moves to `reviewed` after the source pass.
The current count of zero in `matched` means no matching game functions
are awaiting review. Library ranges must have no source coverage.
Generated entries include initializers, finalizers and compiler helpers.
A full build rejects unreviewed, unclassified or pending startup
entries. The command
`./Build survey --inventory` prints the original function boundaries
in the same format as [config/functions.txt](../config/functions.txt).

For each range labelled `VC7.1 STL`, `check-all` compiles
[standard library probes](../tools/library_probe.cpp) against the pinned
headers. The [comparison](../tools/library_probe.py) checks the function
size, instruction bytes, local labels, constants and relocation targets.
Each call to another candidate needs a matching callee with the name
requested by the compiler. This disambiguates short wrappers. Several
template parameters can yield identical code. The probes establish
library membership without assuming those exact C++ source types.
The probe objects never enter the reconstructed image or the game totals.

## Optional disc checks

```sh
./dev.sh ./Build test-disc '/path/to/Tenchu - Return From Darkness.iso'
```

### Disc contents and movies

This reads the game partition directly. It checks names and signatures
in all 738 files and the first decoded word of all 8,466 entries in six
media archives. The test checks all 42 XMV movies against the game
path tables and passes their headers through the
recovered preview and streaming startup paths with a simulated decoder.
The executable also names from.xmv, which is absent from this disc.

### Cameras and archives

The camera test compares the files with the archive index, then runs
the recovered shot player at both frame rates with deterministic draws,
host transforms and scripted collision results. It compares the recovered C++ decompressor with an independent
reader on all 48 Game Over entries in the Japanese, English
and French archives. It also checks the directories of all six .con files
against the two recovered readers and decodes the largest entry of
each through the queued, immediate and file extraction paths.

### Sound, models and animation

A separate comparison connects the stage, scene, player and track
tables to the sound archives. In m.con,
the host tests compare bone tracks and keys in all 69 motion banks and
the geometry, joint hierarchy, clothing and texture uploads for all 82
meshes with independent readers. They replay detail selection at eight
depths and compare 9,288 material draws across three texture sets.
The actor checks follow 113 populated type slots and their equipment
choices to 68 animation tables and 65 blend tables. The disc contains
306 animation references beyond the corresponding bank directories.
The check records their original bank, index, pose and multiplicity.

The i.con checks cover all 543 file slots, 28 stage cloth grids and their
shared texture uploads, including the two-file load on stage 6. They
compare buffer uploads, texture selection, reuse and 1,456 material
draws for the 562 nonempty .msh files. The g.con comparison covers all
161 stage groups, including the queued reads, 509 vertex batches,
7,938 triangle strips and the texture names requested by each part. It
also compares all 7,957 immediate and deferred draws in a fully visible
view.

### Stages, collision and enemies

The BOH.BIN reader checks every group address in all 23 distinct
stage blocks, all eight aliases, and the orientation of the 59,132
nondegenerate triangles. It tests the two stage projections on each of
these triangles in isolation and checks all 30 bamboo groups against the
cut and debris logic. The disc checks also exercise door registration,
layout-specific locks and key use. All 23 scene loaders and their release
callbacks run on the task scheduler. The disc check compares 141
texture groups with t.con and all 252 pause message selections with
the two source banks. The enemy loader checks all 96 EN_SDATA.BIN layouts,
2,470 placements, 1,996 script bindings and the nearest point in each
of the 1,991 scripts.

### Scene tracks and captions

The event tests run 3,768 scene tracks and 56,520 actor tracks from 356
requested scene files through the recovered readers. The structural
checks cover another 223 files with 2,280 cuts outside the mission
requests. Twenty-nine Japanese caption ranges exceed the files selected
by the Xbox loader. All 30 Japanese ranges fit the separate CSJBIN
files. The test checks those files independently and preserves the
original CSBIN requests. The tests use GCC and in-memory inputs.
No original assets are saved.
