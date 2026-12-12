// Bind channels from a shared resource and apply poses to an independent model.
#include "model_motion.h"
#include "model_pool.h"
#include <cmath>
#include "model_channel.h"
#include "block_pool.h"
#include "screen.h"
#include <cassert>
#include <cstring>

unsigned displayFlags;
ApiVector3::ApiVector3() {}
ApiMatrix::ApiMatrix() {}
ApiQuaternion::ApiQuaternion() {}

void *graphicsDevice;
Matrix4 identity;
static int meshes, motions;
static unsigned char animation[32];

int checkModelResource(void *) { return 1; }
int checkModelResource(void *, int mode) { assert(mode == 1); return 1; }
int LegacyModel::close(int) { assert(false); return 0; }
void releaseLegacyInstance(LegacyModel *) { assert(false); }

int Model::open(void *deviceHandle, const char *filename)
{
    assert(filename == modelFiles[2].mesh);
    device = deviceHandle;
    copyModelParts(this, modelResources[2].model);
    ++meshes;
    return 1;
}

int Model::loadMotion(const char *filename, int mode)
{
    assert(filename == modelFiles[2].motion && !mode);
    animation = modelResources[2].animations;
    ++motions;
    return 1;
}

float apiLength3(const ApiVector3 *v)
{
    return std::sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static void testCloth()
{
    ModelAttachment &cloth = activeCloth[0];
    cloth.makeGrid(10, 12, 11, 15);
    cloth.init(graphicsDevice);
    assert(cloth.vertexCount == 120 && cloth.indexCount == 594 && cloth.pinCount == 2);
    assert(cloth.vertices[0].pinned && cloth.vertices[9].pinned && !cloth.vertices[119].pinned);
    assert(cloth.mesh[119].x == 99 && cloth.mesh[119].y == -165 && cloth.mesh[119].v == 1);
    int links = 0;
    for (int i = 0; i < cloth.vertexCount; ++i) {
        const AttachmentVertex &v = cloth.vertices[i];
        for (int j = 0; j < 6 && v.neighbors[j] >= 0; ++j) {
            int neighbor = v.neighbors[j];
            assert(neighbor < cloth.vertexCount && neighbor != i);
            assert(j == 0 || v.restLength[j-1] <= v.restLength[j]);
            const AttachmentVertex &other = cloth.vertices[neighbor];
            int back = 0;
            while (back < 6 && other.neighbors[back] != i)
                ++back;
            assert(back != 6 && other.restLength[back] == v.restLength[j]);
            ++links;
        }
    }
    assert(links == 2 * (9*12 + 11*10 + 9*11));

    Model first, second, third;
    first.setCloth(1);
    second.setCloth(1);
    third.setCloth(1);
    assert(cloth.owner == &first && activeCloth[1].owner == &second && !third.clothEnabled);
    first.setCloth(0);
    third.setCloth(1);
    assert(cloth.owner == &third && third.clothEnabled);
    clearActiveAttachments();
    assert(!cloth.owner && !activeCloth[1].owner);
}

static void testPool()
{
    for (int i = 0; i < 80; ++i) {
        Model *mesh = acquireModel();
        assert(mesh == &modelPool.instances[i] && mesh->poolIndex == i);
        if (i & 1)
            mesh->device = graphicsDevice;
        else
            mesh->animation = animation;
        ModelAttachment *part = modelPool.acquireAttachment();
        assert(part == &modelPool.attachments[i]);
        part->vertexCount = 1;
    }
    assert(!acquireModel() && !modelPool.acquireAttachment());
    for (int i = 0; i < 80; ++i) {
        modelPool.release(&modelPool.instances[i]);
        modelPool.releaseAttachment(&modelPool.attachments[i]);
    }
    for (int i = 0; i < 20; ++i) {
        ModelGroup *groups = modelPool.acquireGroups();
        BoneDescription *bones = modelPool.acquireSkeleton();
        assert(groups == modelPool.groups[i] && bones == modelPool.skeletons[i]);
        groups[0].inUse = groups[1].inUse = 1;
        bones[0].name[0] = bones[1].name[0] = 'X';
    }
    assert(!modelPool.acquireGroups() && !modelPool.acquireSkeleton());
    for (int i = 0; i < 20; ++i) {
        modelPool.releaseGroups(modelPool.groups[i]);
        modelPool.releaseSkeleton(modelPool.skeletons[i]);
        assert(modelPool.groups[i][1].inUse && modelPool.skeletons[i][1].name[0] == 'X');
    }
}

static void testInstance(Model &resource)
{
    alignas(16) unsigned char memory[16384], bitmap[8];
    Allocation records[16];
    resourcePool.init(memory, sizeof(memory), bitmap, 256, records, 16);
    ModelLighting actor = {};
    assert(!loadActorModel(&actor, 3, 0) && !actor.joints);
    resource.resourceId = 2;
    modelResources[2].animations = animation;
    modelResources[2].lighting = &resource;
    modelResources[2].parts[0] = 1;
    resource.attachmentCount = 1;
    resource.attachments[0] = modelPool.acquireAttachment();
    resource.attachments[0]->vertexCount = 3;
    assert(loadActorModel(&actor, 2, 0));
    assert(meshes == 1 && motions == 1 && actor.motion == animation);
    assert(actor.jointCount == 31 && actor.joints && actor.motionFlags == NoMotion);
    assert(actor.joints[33].flags == 0 && actor.lightScale.x == 128);
    assert(actor.renderFlags == 15 && actor.flags == 6 && actor.lightIndex == 1);
    Model *instance = actor.instance;
    assert(instance != &resource && instance->groups == resource.groups);
    assert(instance->attachments[0] != resource.attachments[0]);
    assert(instance->attachments[0]->vertexCount == 3);
    for (int i = 0; i < 4; ++i)
        assert(actor.channels[i]->index == i && actor.channels[i]->data == &resource);
    JointPose *joints = actor.joints;
    assert(!setActorAppearance(&actor, 3));
    modelResources[3] = modelResources[2];
    modelResources[3].flags = ModelReady | 2 | 16;
    assert(setActorAppearance(&actor, 3));
    assert(actor.joints == joints && actor.instance == instance && actor.renderFlags == 0x102);
    assert(!actor.channels[0] && actor.channels[1]->modelId == 3 && !actor.channels[2]);
    assert(meshes == 1 && motions == 1);
    releaseActorModel(&actor);
    assert(!actor.joints && !actor.channels[1] && !actor.resource);
    for (unsigned char bits : bitmap)
        assert(!bits);
    assert(modelPool.acquireAttachment() == &modelPool.attachments[1]);
    assert(resource.attachments[0]->vertexCount == 3);
}

int main()
{
    graphicsDevice = &identity;
    testCloth();
    testPool();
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
    testInstance(resource);
}
