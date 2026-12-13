#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -ffp-contract=off -std=c++17 -fno-pie -no-pie -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/{enemies,patrol,sight,enemy_frame,enemy_master}.cpp \
    src/stage/{active,area,area_active,area_layers,bounds,actors,actor_action,actor_status,actor_position,actor_fall,fallen,footsteps,position}.cpp \
    src/collision/{archive,body,bounds,grid,group,intersection,leaves,terrain,trace,triangle}.cpp src/lighting/{query,stage}.cpp src/model/pose.cpp \
    src/stage/aura_presets.cpp \
    src/stage/enemy_{area,attention,command,data,defeat,effects,funds,init,input,layer,master,path,placements,playback,remote,roster,run,script,sight,spawn,target,trace,update}.cpp \
    src/math/{angles,copy,distance,matrix,orientation,products,truncate,vector}.cpp src/items/carried.cpp \
    src/system/{block_pool,task}.cpp -o .build/test-enemies
