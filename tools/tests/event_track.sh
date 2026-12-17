#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/event_track.cpp \
    src/stage/{event_track,event_prop_types}.cpp src/items/carried.cpp \
    src/model/submit.cpp src/math/{angles,copy}.cpp "$@" -o .build/test-event_track
