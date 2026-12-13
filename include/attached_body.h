#pragma once

#include "collision.h"
#include "lighting.h"

// Both the Weapon tasks and the pooled WepMst entries install the same
// alternate draw callback. Their layouts diverge after the joint number.
struct AttachedBody : CollisionBody {
    unsigned short phase;
    short frame;
    union { unsigned short id, preset; };
    union { short trailIndex, timer; };
    union { ModelLighting lighting, model; };
    struct Actor *owner;
    union { ModelLighting *parentModel, *parent; };
    union { short trailFrame, embeddingIndex; };
    union { unsigned short mode, joint; };
};
