#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -ffp-contract=off -std=c++17 -fno-pie -no-pie -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/{collision,doors,props}.cpp \
    src/collision/{archive,body,body_list,bounds,group,intersection,leaves,radius,trace,triangle}.cpp src/model/{legacy_files,pose}.cpp src/system/{block_pool,task}.cpp \
    src/stage/{active,bounds,door_data,door_lock,door_slide,door_zone,doors,item_actions,item_boxes,register_door,triggers}.cpp \
    src/stage/{bamboo,breakable,prop_handlers,prop_hit,prop_particles,prop_task,props,shard,shard_data,shard_slots}.cpp \
    src/math/{angles,copy,distance,orientation,products,vector}.cpp -o .build/test-collision
