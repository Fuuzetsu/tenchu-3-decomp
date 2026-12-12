#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/{areas,relocate}.cpp \
    src/stage/area_{active,change,files,load,meshes,queue,reads,tables,transition}.cpp \
    src/stage/{initial_areas,map_tables,relocate,replacements,intro,restore_player,actors}.cpp src/model/frame_nodes.cpp src/math/{angles,copy,orientation,vector}.cpp \
    -o .build/test-areas
