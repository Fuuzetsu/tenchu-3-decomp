#!/usr/bin/env bash
set -euo pipefail
mkdir -p .build
g++ -O2 -ffp-contract=off -std=c++17 -fno-pie -no-pie -fno-builtin -fno-strict-aliasing -ffunction-sections -Wl,--gc-sections \
    -Iinclude -D__stdcall= '-D__declspec(x)=' tools/tests/collision.cpp \
    src/collision/{archive,body,bounds,group,intersection,leaves,radius,trace,triangle}.cpp src/model/pose.cpp src/system/block_pool.cpp \
    src/math/{copy,distance,orientation,products,vector}.cpp -o .build/test-collision
