#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-pie -no-pie -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/collision.cpp \
    src/collision/{archive,bounds,triangle}.cpp src/system/block_pool.cpp \
    src/math/{copy,distance,orientation,products,vector}.cpp -o .build/test-collision
