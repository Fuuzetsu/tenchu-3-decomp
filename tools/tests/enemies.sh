#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -ffp-contract=off -std=c++17 -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/{enemies,patrol,enemy_frame}.cpp \
    src/stage/{actors,actor_action,actor_status,actor_position,actor_fall,fallen,footsteps,position}.cpp src/collision/body.cpp \
    src/stage/enemy_{area,attention,command,data,effects,init,input,layer,path,placements,playback,remote,roster,run,script,spawn,update}.cpp \
    src/math/{angles,copy,distance,matrix,orientation,vector}.cpp src/items/carried.cpp \
    src/system/{block_pool,task}.cpp -o .build/test-enemies
