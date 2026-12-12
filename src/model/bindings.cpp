#include "block_pool.h"
#include "model.h"
#include "model_channel.h"
#include "screen.h"

Model *findChannelModel(int modelId, int index, int variant, int key)
{
    const char *group;
    Model *match = 0;
    Model *resource = modelResources[modelId].model;
    if (index == Eyes)
        group = "Eyes";
    if (index == Mouth)
        group = "Mouth";
    if (index == RightHand)
        group = "RHand";
    if (index == LeftHand)
        group = "LHand";
    if (resource->hasChannel(group, variant, key))
        match = resource;
    return match;
}

int releaseModelChannel(ModelChannel *channel)
{
    resourcePool.release((void **)&channel);
    return 1;
}

ModelChannel *createModelChannel(int modelId, int index, ModelLighting *model)
{
    ModelChannel *channel;
    resourcePool.allocate((void **)&channel, sizeof(*channel));
    channel->modelId = modelId;
    channel->index = index;
    channel->unknown1c = 0;
    channel->resource = findChannelModel(channel->modelId, channel->index, 0, 0);
    channel->data = channel->resource;
    channel->speed = 0.0f;
    channel->weight = 0.0f;
    channel->unknown14 = 0;
    channel->from = 0;
    channel->to = 0;
    channel->flags = 0;
    channel->commandIndex = 0;
    return channel;
}

int applyModelChannel(ModelChannel *channel, ModelLighting *model)
{
    const char *channelPart;
    Model *actorModel;
    // The original clears these four locals, then uses the channel directly.
    int previousKey, beginIndex, newIndex, frame;
    unsigned state;
    beginIndex = frame = 0;
    newIndex = previousKey = 0;
    channel->unknown1c = 0;
    state = model->viewDetail[modelView] & 3;
    if (displayFlags & 0x8000)
        state = 0;
    if (state > 1)
        return 0;

    if (channel->index == Eyes)
        channelPart = "Eyes";
    if (channel->index == Mouth)
        channelPart = "Mouth";
    if (channel->index == RightHand)
        channelPart = "RHand";
    if (channel->index == LeftHand)
        channelPart = "LHand";
    actorModel = model->instance;
    actorModel->setChannel(channelPart, channel->from, channel->to, channel->weight, 1);
    return 0;
}
