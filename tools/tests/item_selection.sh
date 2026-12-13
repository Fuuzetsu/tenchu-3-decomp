#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
archive=()
output=.build/test-item_selection
if [[ ${1:-} == disc ]]; then
    archive=(-DDISC_ARCHIVE src/system/archive.cpp)
    output+=-disc
fi
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/item_selection.cpp "${archive[@]}" \
    src/title/{item_window,item_room,item_load,item_room_data,item_menu}.cpp src/stage/flame_lists.cpp \
    src/draw/{effect_queue,sprite}.cpp src/math/{angles,distance,copy}.cpp \
    src/system/{block_pool,task,input_state,game_state}.cpp src/save/{settings,progress}.cpp \
    src/items/{defaults,icons,inventory,limits,loadout,menu,selection,storage}.cpp -o "$output"
