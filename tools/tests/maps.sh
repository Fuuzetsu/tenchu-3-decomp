#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/maps.cpp \
    src/stage/{area,load_maps,map_select,map_tables,relocate,replacements}.cpp src/collision/terrain.cpp \
    src/math/{copy,matrix,truncate,vector}.cpp src/system/block_pool.cpp -o .build/test-maps
