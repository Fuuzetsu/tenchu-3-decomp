#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/{event_commands,event_choice}.cpp \
    src/stage/{event_commands,event_choice,event_state,event_music,event_cut,event_timing,event_camera}.cpp \
    src/draw/{color,instance,queue,submit,packet_api}.cpp src/math/{copy,vector,truncate}.cpp \
    "$@" -o .build/test-event_commands
