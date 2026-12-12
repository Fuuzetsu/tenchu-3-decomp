#include "model_channel.h"
#include "linkage.h"

extern DATA_SECTION const ChannelCommand blink[] = {
    {ChannelBlend, 10, 0, 1, 5.0f},
    {ChannelBlend, 10, -1, 0, 10.0f},
    {ChannelWait, 120, 0, 0, 0.0f},
    {ChannelJump, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand blinkAlternate[] = {
    {ChannelBlend, 10, 4, 5, 5.0f},
    {ChannelBlend, 10, -1, 4, 10.0f},
    {ChannelWait, 120, 0, 0, 0.0f},
    {ChannelJump, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes2[] = {
    {ChannelBlend, 60, -1, 2, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes3[] = {
    {ChannelBlend, 60, -1, 3, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes6[] = {
    {ChannelBlend, 60, -1, 6, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes7[] = {
    {ChannelBlend, 60, -1, 7, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes8[] = {
    {ChannelBlend, 60, -1, 8, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes0To5[] = {
    {ChannelBlend, 20, -1, 0, 3.0f},
    {ChannelBlend, 10, -1, 5, 5.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand blinkFrom6[] = {
    {ChannelBlend, 10, 6, 1, 5.0f},
    {ChannelBlend, 10, -1, 6, 10.0f},
    {ChannelWait, 120, 0, 0, 0.0f},
    {ChannelJump, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes0[] = {
    {ChannelBlend, 60, -1, 0, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes1[] = {
    {ChannelBlend, 60, -1, 1, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes4[] = {
    {ChannelBlend, 60, -1, 4, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand eyes5[] = {
    {ChannelBlend, 60, -1, 5, 3.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand talk[] = {
    {ChannelBlend, 10, 0, 1, 5.0f},
    {ChannelBlend, 10, -1, 2, 10.0f},
    {ChannelBlend, 10, -1, 3, 10.0f},
    {ChannelBlend, 10, -1, 1, 10.0f},
    {ChannelBlend, 10, -1, 0, 10.0f},
    {ChannelBlend, 10, -1, 3, 10.0f},
    {ChannelBlend, 10, -1, 2, 10.0f},
    {ChannelBlend, 10, -1, 0, 10.0f},
    {ChannelBlend, 10, -1, 2, 10.0f},
    {ChannelBlend, 10, -1, 1, 10.0f},
    {ChannelBlend, 10, -1, 3, 10.0f},
    {ChannelBlend, 10, -1, 0, 10.0f},
    {ChannelJump, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand talkAlternate[] = {
    {ChannelBlend, 10, 6, 8, 5.0f},
    {ChannelBlend, 10, -1, 6, 10.0f},
    {ChannelBlend, 10, -1, 8, 10.0f},
    {ChannelBlend, 10, -1, 6, 10.0f},
    {ChannelBlend, 10, -1, 8, 10.0f},
    {ChannelBlend, 10, -1, 6, 10.0f},
    {ChannelBlend, 10, -1, 8, 10.0f},
    {ChannelBlend, 10, -1, 6, 10.0f},
    {ChannelJump, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand mouth0[] = {
    {ChannelBlend, 60, -1, 0, 5.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand mouth6[] = {
    {ChannelBlend, 60, -1, 6, 5.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand mouth4[] = {
    {ChannelBlend, 60, -1, 4, 30.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand mouth5[] = {
    {ChannelBlend, 60, -1, 5, 5.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand mouth0To1[] = {
    {ChannelBlend, 20, -1, 0, 3.0f},
    {ChannelBlend, 10, -1, 1, 5.0f},
    {ChannelStop, 0, 0, 0, 0.0f},
};

extern DATA_SECTION const ChannelCommand mouthLoop[] = {
    {ChannelBlend, 10, -1, 0, 5.0f},
    {ChannelBlend, 10, -1, 4, 5.0f},
    {ChannelJump, 0, 0, 0, 0.0f},
};

DATA_SECTION const ChannelCommand *eyeSequences[] = {
    blink, blinkAlternate, eyes2, eyes3, eyes6, eyes7, eyes8,
    eyes0To5, blinkFrom6, eyes0, eyes1, eyes4, eyes5
};

DATA_SECTION const ChannelCommand *mouthSequences[] = {
    talk, talkAlternate, mouth0, mouth6, mouth4, mouth5, mouth0To1,
    mouthLoop
};

int blendModelChannel(ModelLighting *model, int channel, int key, float duration)
{
    ModelChannel *track = model->channels[channel];
    if (!track)
        return 0;
    track->flags &= ~ChannelPlaying;
    track->from = track->to;
    track->to = key;
    if (duration != 0.0f) {
        track->weight = 0.0f;
        track->speed = 1.0f / duration;
    } else {
        track->weight = 1.0f;
        track->speed = 0.0f;
    }
    return 1;
}

void playModelChannel(ModelLighting *model, int channel, int index, int option)
{
    const ChannelCommand *sequence = 0;
    ModelChannel *track = model->channels[channel];
    if (!track)
        return;

    switch (channel) {
    case Eyes:
        sequence = eyeSequences[index];
        break;
    case Mouth:
        sequence = mouthSequences[index];
        break;
    }
    track->sequence = sequence;
    track->commandIndex = 0;
    if (option)
        track->flags |= ChannelOption;
    else
        track->flags &= ~ChannelOption;
    track->flags &= ~ChannelEnded;
    track->flags |= ChannelPlaying;
    track->delay = 0;
}

int advanceChannelSequence(ModelChannel *channel)
{
    int stop = 0;
    if (channel->flags & ChannelEnded)
        return 0;
    if (channel->flags & ChannelTimed) {
        if (channel->timeLeft-- < 0) {
            channel->flags &= ~(ChannelPlaying | ChannelOption | ChannelTimed);
            channel->flags |= ChannelEnded;
            channel->weight = 0.0f;
            channel->speed = 0.25f;
            channel->from = channel->to;
            channel->delay = 0;
            if (channel->from > 3)
                channel->to = 6;
            else
                channel->to = 0;
            return 1;
        }
    }
    if (channel->delay-- > 0)
        return 0;

    if (channel->flags & ChannelReset) {
        if (channel->flags & ChannelReturning) {
            channel->flags &= ~(ChannelReset | ChannelReturning);
            channel->flags &= ~(ChannelPlaying | ChannelOption | ChannelTimed);
            channel->flags |= ChannelEnded;
            return 1;
        }
        channel->flags |= ChannelReturning;
        channel->weight = 0.0f;
        channel->speed = 0.1f;
        channel->from = channel->to;
        channel->to = 0;
        channel->delay = 10;
        return stop;
    }

    const ChannelCommand *action = &channel->sequence[channel->commandIndex];
    ++channel->commandIndex;
    channel->delay = action->delay;
    switch (action->opcode) {
    case ChannelBlend:
        if (action->duration != 0.0f) {
            channel->weight = 0.0f;
            channel->speed = 1.0f / action->duration;
        } else {
            channel->weight = 1.0f;
            channel->speed = 0.0f;
        }
        if (action->from != -1)
            channel->from = action->from;
        else
            channel->from = channel->to;
        channel->to = action->to;
        break;
    case ChannelStop:
        channel->flags |= ChannelEnded;
        stop = 1;
        --channel->commandIndex;
        break;
    case ChannelJump:
        channel->commandIndex = action->delay;
        channel->delay = 0;
        break;
    }
    return stop;
}

int updateModelChannel(ModelChannel *channel)
{
    int finished = 0;
    if (channel->flags & ChannelPlaying)
        advanceChannelSequence(channel);
    channel->weight += channel->speed;
    if (channel->weight > 1.0f) {
        channel->weight = 1.0f;
        finished = 1;
    }
    return finished;
}
