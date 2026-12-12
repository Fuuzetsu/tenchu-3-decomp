#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/loading.cpp \
    src/model/{files,legacy_files,load_parts,locations,requests,resources}.cpp \
    src/stage/{bamboo,common_resources,model_lists,moon,multiplayer,object_buffers,preview,prop_task}.cpp \
    src/stage/{scene_load,scenery,selection_resources,stage_resources,stage9_swap,stage30,startup_resources}.cpp \
    src/system/{block_pool,task}.cpp src/math/{angles,copy}.cpp -o .build/test-loading
