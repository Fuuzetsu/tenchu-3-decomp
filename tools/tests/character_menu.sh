#!/usr/bin/env bash
# Run the selector with synthetic clips or feed its animation bank from the disc.
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-strict-aliasing -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/character_menu.cpp \
    src/title/{character_menu,character_art,character_load,character_lights,character_labels}.cpp \
    src/title/{character_scenery,character_wave,character_shadow,character_figure,character_equipment,character_pose}.cpp \
    src/lighting/{stage,lights,presets}.cpp src/draw/{sprite,effect_queue}.cpp \
    src/model/{mark_motion,motion,banks,bones,step,playback}.cpp \
    src/math/{angles,copy,orientation,vector,projection,truncate,rotation,matrix}.cpp \
    src/stage/{wind,weapon_effects}.cpp src/save/progress.cpp \
    src/system/{block_pool,task,game_state,input_state}.cpp -o .build/test-character_menu
