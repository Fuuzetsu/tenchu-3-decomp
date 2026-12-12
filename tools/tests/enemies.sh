#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -ffp-contract=off -std=c++17 -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/{enemies,patrol}.cpp \
    src/stage/{actors,actor_action,actor_status,fallen}.cpp src/collision/body.cpp \
    src/stage/enemy_{area,command,data,effects,init,layer,path,placements,roster,script,spawn,update}.cpp \
    src/math/{angles,copy,distance,orientation,vector}.cpp src/items/carried.cpp \
    src/system/{block_pool,task}.cpp -o .build/test-enemies
