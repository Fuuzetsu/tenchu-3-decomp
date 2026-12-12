#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/mesh.cpp \
    src/model/{bones,detail,legacy_files,mesh,mesh_data,pool,pool_init,stage_cloth,stage_cloth_init}.cpp -o .build/test-mesh
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/legacy.cpp \
    src/model/{cache,legacy_cache,legacy_cache_init,legacy_draw,legacy_files,legacy_init,legacy_mesh,legacy_slots}.cpp \
    src/draw/{instance,queue,texture_cache,textures}.cpp src/system/media_index.cpp -o .build/test-legacy
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/geometry.cpp \
    src/model/{frame_nodes,stage_archive,stage_draw,stage_geometry,stage_mesh}.cpp src/system/media_index.cpp -o .build/test-geometry
