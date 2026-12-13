#pragma once

// Spread shots store the ring slot one short earlier than the other items.
#define START_THROWN_TRAIL(s, slot) \
    s.left.x = -2; s.left.y = 0; s.left.z = 0; s.left.w = 1;               \
    s.right.x = 2; s.right.y = 0; s.right.z = 0; s.right.w = 1;            \
    s.head.x = 32; s.head.y = 32; s.head.z = 32; s.head.w = 128;           \
    s.tail.x = 32; s.tail.y = 32; s.tail.z = 32; s.tail.w = 0;             \
    s.shot->slot = trackWorldItem(ITEM);                                   \
    initMotionTrail(&itemManager->trails[s.shot->slot],                    \
                    &s.left, &s.right, &s.head, &s.tail)
