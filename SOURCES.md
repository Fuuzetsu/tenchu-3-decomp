# Evidence and tools

## Research inputs

| Input | SHA-256 |
| --- | --- |
| Xbox game partition | `0b667b806ef14142842f04a550af81eb3d5657f4c13e945bc029e953766fbaba` |
| Xbox default.xbe | `e7a2909056a56f38f857d9abb23724a10ae377b7dc39de3522ecac9e8915faef` |
| Xbox default_xbe_dump.txt | `1a1e933d3ef51de472e153602e3fdc91f1428bb4560a8d9f9e8d4fd9b1101f6f` |
| Prototype default.xbe | `17dcbb79aea4767b8f25c5d0cb21750f18945d9846dd96f27777b9c7acaf6d93` |
| PS2 SLUS_203.97 | `c2f8a5170598037573fd33d2d7a9974568d838ffa7cbe976ed21f3d8a8c1503d` |

Only the retail Xbox game partition or its standalone executable is
needed for the full comparison. The [source check](docs/VERIFICATION.md#public-source-check)
uses none of these files.

The prototype uses a different build and library revision. Its header and
debug strings were checked for symbols. The US PS2 executable has empty
ELF string and symbol tables. Both are optional research evidence only.
The Xbox executable provides the addresses, instructions, layout and
constants used for reconstruction. Names are inferred unless identified as
original.

The optional XBE Dumper report agrees with the executable on all 18
section layouts and stored digests. Its retail list of 143 kernel imports
matches the ordinal table at 0x400f60. The first three slots identify
critical section calls from 0x2ff030, 0x2ff0f0 and 0x2ff130. The three
[AudioLock methods](src/audio/locks.cpp) belong to the recovered audio
service. The kernel implementations remain external.
The report flags a failed RSA check. Computing SHA-1 over each little-endian
raw length followed by the section bytes reproduces 17 stored digests,
including .text. Only XONLINE differs, as the report also indicates.
The cause is unknown. The original file hash above remains the target
and reconstruction preserves XONLINE unchanged.

## Precedents

* [Tenchu 2](https://github.com/Fuuzetsu/tenchu-2-decomp/tree/01105dba249659c2331768510cffd78fee6daf8e)
  at `01105dba` supplies the development shell wrapper, nixpkgs-tools
  lock input, workflow and ignore conventions. See its dev.sh, flake.lock,
  README.md, AGENTS.md and docs/HUMANISATION.md.
* The [later Tenchu 2 workflow](https://github.com/Fuuzetsu/tenchu-2-decomp/tree/3d23f71c00824fb07993d442b0ec378b4cd3e490)
  informed the public source check, Git history audit, tests and
  contributor guide. The Xbox source check uses the relocated COFF
  sections and the Xbox virtual addresses.
* The first [Tenchu project](https://github.com/Fuuzetsu/tenchu-decomp/tree/78c1d9725eb5bd7da87b974ab87a3395f36619d8)
  was inspected at `78c1d972` for layout. The earlier projects are independent
  of the Xbox build.
* Local nixpkgs `427458ad`, pkgs/by-name/wi/wibo/package.nix, was checked
  for available wibo versions. The pinned executable in flake.nix is newer.

## Continuous integration

The [workflow](.github/workflows/ci.yml) pins the commits for
[checkout](https://github.com/actions/checkout/releases/tag/v7.0.1),
[install-nix-action](https://github.com/cachix/install-nix-action/releases/tag/v32.1.1)
and [upload-artifact](https://github.com/actions/upload-artifact/releases/tag/v7.0.2).
The build environment comes from [flake.lock](flake.lock) and
[flake.nix](flake.nix).

## Compiler

The [Halo 2 compiler notes](https://github.com/kirklandsig/halo2-decompiled)
suggested testing MSVC 13.10.3077 for this XDK generation. The
[Thief 3 tool survey](https://veradictus.github.io/Thief3-Decomp/research/llm-matching)
identified the Win32 compiler bundle. Actual compiler choice and flags are
tested against this game's own code.

[flake.nix](flake.nix) pins [wibo 1.2.0](https://github.com/decompals/wibo/releases/tag/1.2.0)
and the Win32 7.1 compiler in the
[20261205 tools release](https://github.com/dbalatoni13/compilers/releases/tag/compilers_20261205).
Nix checks both hashes and extracts the compiler, required DLLs and
Win32 7.1 headers. Only the standard library identification probes use
those headers. They are built separately from the game sources.
No compiler, Xbox SDK, original executable or extracted game asset is checked in.

## Graphics interfaces

The Xbox render and texture-stage state numbers in
[include/render.h](include/render.h) were checked against the
[Cxbx-Reloaded Xbox types](https://github.com/Cxbx-Reloaded/Cxbx-Reloaded/blob/585c49a50af1255ab155099e06f24505f9c5a800/src/core/hle/D3D8/XbD3D8Types.h).
Only declarations for calls from the game are needed. Implementations stay
in the original executable.

## Xbox matching precedents

* [Halo 1 project setup](https://github.com/punpckhdq/halo/blob/31d0e6d924c1d4b4fc3def2cf3a6a71c890331fb/tools/project_x86.py)
  targets an earlier debug executable and uses separate symbol metadata.
* [Halo 2 function discovery](https://github.com/kirklandsig/halo2-decompiled/blob/d3839e98fc2b68024c2566639fcff997e13ad63d/tools/functions.py)
  treats jump tables as part of their functions. Its
  [library signatures](https://github.com/kirklandsig/halo2-decompiled/blob/d3839e98fc2b68024c2566639fcff997e13ad63d/tools/libsig.py)
  require library objects. Here the XBE itself supplies section, call
  and .XTLID evidence. No Halo source, SDK or symbol files enter the build.
* [Jet Set Radio Future](https://github.com/andrewnakas/jsrf-decomp)
  separates game and engine functions from library counts and checks
  relocated references as well as instructions. Its Visual C++ 7.0 and
  library build 4134 differ from the toolchain and build 5849 evidence
  here. The comparison required no code or toolchain changes.

## Mission results

The optional PS2 comparison at SLUS_203.97 VA 0x2bed80 corroborates the
28-byte record stride, offsets 8, 10, 12, 14 and 22 and their score weights.
The Xbox function at 0x2b1700 has an extra test on the halfword at offset
24. No PS2 code or data enters the build.

The 28 paired layer records and three additional color pairs at
Xbox VA 0x4fb1a8 match 696 bytes at file offset 0x353c60 in
SLUS_203.97. The PS2 file has eight padding bytes before the
32-byte map at offset 0x353f20. The Xbox map follows immediately
at VA 0x4fb460. Both the map and the records are checked against
the Xbox executable. The comparison supports the boundaries and
does not establish the purpose of unused entries.

The [PS2 manual](https://www.videogamemanual.com/PS2/Tenchu-%20Wrath%20of%20Heaven%20%28USA%29.pdf#page=13)
and [Xbox preview](https://www.worthplaying.com/article/2004/2/19/previews/15348-xbox-preview-tenchu-return-from-darkness/)
provided terminology for interpreting results. The Xbox instructions determine
the deductions. An [Xbox cheat list](https://gamegenie.com/cheats/xbox/TenchuReturnFromDarkness.html)
also describes a score adjustment consistent with the input handler at 0x2519d8.

## File loader compiler comparison

The [Black & White tool manifest](https://github.com/openblack/bw1-decomp/blob/main/tools/download_tool.py)
identified the [Win32 7.0 compiler](https://github.com/roblabla/MSVC-7.0-Portable/releases/tag/release)
used for a local /GS comparison. The archive SHA-256 was
`9b995af7ff4b31f7d8cc91194f54e21a0a07ff6be360a94e9aa3686649b3f072`.
The probe did not match. The project continues to build with 7.1.

## Vertex shader encoding

The [XboxDevWiki NV2A instruction layout](https://xboxdevwiki.net/index.php?title=NV2A/Vertex_Shader&oldid=7422)
supplied bit positions, operation numbers, register names and the constant
bank offset. The vertex element numbers follow the Cxbx-Reloaded types
linked above. The programs, register choices, parallel operations and
comments come from the game at 0x4a5b0 and its constant uploads. The
assembler and arithmetic tests are local implementations.
