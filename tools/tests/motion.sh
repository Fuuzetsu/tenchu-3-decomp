#!/usr/bin/env bash
# Shared by the synthetic pose tests and the motion bank disc checks.
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/motion.cpp \
    src/math/{copy,distance,matrix,orientation,products,rotation,vector}.cpp src/system/game_state.cpp src/collision/body.cpp \
    src/model/{banks,bones,break_apart,detached,floor,evaluate,files,keys,motion,playback,pool,pool_init,pose,resources,sample,stage_visibility,step,visibility}.cpp -o .build/test-motion
