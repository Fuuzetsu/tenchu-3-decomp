#pragma once

#include "lighting.h"

enum ChannelIndex { Eyes, Mouth, RightHand, LeftHand };
enum ChannelOpcode { ChannelWait, ChannelBlend, ChannelStop, ChannelJump };
enum ChannelFlags {
    ChannelPlaying = 1, ChannelEnded = 2, ChannelOption = 4,
    ChannelTimed = 8, ChannelReset = 16, ChannelReturning = 32
};

struct ChannelCommand {
    short opcode, delay;
    short from, to;
    float duration;
};

struct ModelChannel {
    struct Model *data, *resource;
    float weight, speed;
    short modelId, index, unknown14;
    short from, to;
    unsigned short flags;
    int unknown1c;
    const ChannelCommand *sequence;
    int timeLeft, commandIndex, delay;
};

int advanceChannelSequence(ModelChannel *channel);
int updateModelChannel(ModelChannel *channel);

Model *findChannelModel(int modelId, int index, int variant, int key);
int releaseModelChannel(ModelChannel *channel);
ModelChannel *createModelChannel(int modelId, int index, ModelLighting *model);
int applyModelChannel(ModelChannel *channel, ModelLighting *model);
