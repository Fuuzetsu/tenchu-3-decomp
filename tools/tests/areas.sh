#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/areas.cpp \
    src/stage/area_{active,change,files,load,meshes,queue,reads,tables,transition}.cpp \
    src/stage/{initial_areas,map_tables}.cpp src/model/frame_nodes.cpp src/math/{copy,orientation,vector}.cpp \
    -o .build/test-areas
