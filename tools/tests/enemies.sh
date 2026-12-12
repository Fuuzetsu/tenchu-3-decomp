#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -ffp-contract=off -std=c++17 -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/{enemies,patrol}.cpp \
    src/stage/{actors,enemy_area,enemy_command,enemy_data,enemy_path,enemy_placements,enemy_roster,enemy_script,enemy_spawn,fallen}.cpp \
    src/math/{angles,copy,distance,orientation,vector}.cpp src/items/carried.cpp \
    src/system/{block_pool,task}.cpp -o .build/test-enemies
