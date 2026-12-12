#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/mesh.cpp \
    src/model/{bones,detail,legacy_files,mesh,mesh_data,pool,pool_init,stage_cloth,stage_cloth_init}.cpp -o .build/test-mesh
