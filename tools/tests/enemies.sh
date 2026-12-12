#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -ffp-contract=off -std=c++17 -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/enemies.cpp \
    src/stage/{enemy_data,enemy_path}.cpp src/math/{copy,distance,vector}.cpp \
    src/system/block_pool.cpp -o .build/test-enemies
