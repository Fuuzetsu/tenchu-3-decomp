// Bind channels from a shared resource and apply poses to an independent model.
#include "model.h"
#include "model_channel.h"
#include "block_pool.h"
#include "screen.h"
#include <cassert>
#include <cstring>

unsigned displayFlags;
ApiVector3::ApiVector3() {}
ApiMatrix::ApiMatrix() {}
ApiQuaternion::ApiQuaternion() {}

int main()
{
    alignas(16) unsigned char memory[2048], bitmap[1];
    Allocation records[8];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 8);
    resetModelResources();
    assert(!getModel(ModelResourceCount) && !getModel(~0u));
    for (int i = 0; i < ModelResourceCount; ++i) {
        assert(!getModel(i) && !modelReady(i) && !animationBank(i));
        assert(modelResources[i].parts[0] == -1 && modelResources[i].parts[3] == -1);
    }
    assert(!std::strcmp(modelFiles[92].motion, "COMON\\MULTI.v2"));
    Model resource = {}, instance = {};
    ModelGroup groups[5] = {};
    resource.groups = instance.groups = groups;
    resource.groupCount = instance.groupCount = 5;
    ModelLighting lighting = {};
    lighting.instance = &instance;
    modelResources[2].model = &resource;
    modelResources[2].flags = ModelReady | ModelUnavailable;
    assert(!getModel(2) && !modelReady(2));
    modelResources[2].flags = ModelReady;
    assert(getModel(2) == &resource && modelReady(2));

    const char *names[] = {"Eyes", "Mouth", "RHand", "LHand", "Eyes"};
    for (int i = 0; i < 5; ++i) {
        ModelMaterial &material = groups[i].materials[0];
        groups[i].materialCount = 1;
        std::strcpy(material.name, names[i]);
        material.keys = 5;
    }
    assert(!resource.hasChannel("eyes", -1, -1));
    assert(resource.hasChannel("Eyes", -1, -1));
    assert(!resource.hasChannel("Eyes", 1, 0) && !resource.hasChannel("Eyes", 0, 1));
    assert(!findChannelModel(2, Mouth, 0, 1));
    groups[1].materialCount = 2;
    std::strcpy(groups[1].materials[1].name, "Eyes");
    instance.setMaterialOption("Eyes", 3);
    assert(groups[0].materials[0].option == 3 && groups[4].materials[0].option == 3);
    assert(!groups[1].materials[0].option && groups[1].materials[1].option == 3);
    lighting.viewDetail[1] = 2;
    for (int i = 0; i < 4; ++i) {
        ModelChannel *channel = createModelChannel(2, i, &lighting);
        assert(channel && channel->data == &resource && channel->index == i);
        lighting.channels[i] = channel;
        assert(blendModelChannel(&lighting, i, 2, 4));
        assert(!updateModelChannel(channel));
        modelView = 1;
        displayFlags = 0;
        applyModelChannel(channel, &lighting);
        assert(!instance.blends[i].to);
        if (i & 1)
            displayFlags = 0x8000;
        else
            modelView = 0;
        applyModelChannel(channel, &lighting);
        assert(instance.blends[i].to == 2 && instance.blends[i].weight == 0.25f);
        assert(!resource.blends[i].to && !instance.blends[4].to);
        assert(releaseModelChannel(channel) && !bitmap[0]);
    }
    instance.setChannel("Eyes", 0, 1, 0.6f, 1);
    assert(instance.blends[0].to == 2);
    groups[0].materials[0].keys = 0;
    instance.setChannel("Eyes", 2, 0, 0.8f, 1);
    assert(instance.blends[0].to == 2 && instance.blends[4].from == 2);
}
