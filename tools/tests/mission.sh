#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -std=c++17 -fno-builtin -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/mission.cpp \
    src/stage/{actor_status,actor_tasks,actors,bounds,caption_tables,clear_event,door_data,door_zone}.cpp \
    src/stage/{event_load,event_music,event_state,event_tables,event_transition,event_triggers,events,restore_player}.cpp \
    src/system/game_state.cpp -o .build/test-mission
