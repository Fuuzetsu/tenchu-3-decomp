#pragma once

#include "stage.h"
#include "draw_packets.h"

struct AnimationChange {
    unsigned char animation;
    signed char blendFrames;
    unsigned char source, actorIndex;
    unsigned short unknown04;
};

extern AnimationChange playerAnimationChanges[2];
extern AnimationChange actorAnimationChanges[];
extern SpritePacket *spriteBuffer;
float fitAnimationPose(struct JointPose *buffer, ModelLighting *model, int id);
void drawAimMarker(int visible, int valid, int player);
