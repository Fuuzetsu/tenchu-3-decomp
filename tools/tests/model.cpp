// Bind channels from a shared resource and apply poses to an independent model.
#include "model_motion.h"
#include "model_pool.h"
#include "media_archive.h"
#include "model_cache.h"
#include "render.h"
#include "model_channel.h"
#include "block_pool.h"
#include "screen.h"
#include "model_draw.h"
#include "fade.h"
#include "view.h"
#include <cassert>
#include <cmath>
#include <cstring>

unsigned displayFlags;
ViewState primaryView, secondaryView;
ViewState *activeView;
short screenFadeAlpha;
unsigned renderFrame;
void drawDebugBounds(const Vec4 *, const Vec4 *, unsigned, int) { assert(false); }

ApiVector4::ApiVector4() {}
ApiVector4 *apiTransform4(ApiVector4 *out, const ApiVector4 *in, const Matrix4 *matrix)
{
    const float source[] = {in->x, in->y, in->z, in->w};
    float dest[4] = {};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            dest[c] += source[r] * matrix->elements[r][c];
    *static_cast<Vec4 *>(out) = {dest[0], dest[1], dest[2], dest[3]};
    return out;
}

ApiVector3::ApiVector3() {}
ApiMatrix::ApiMatrix() {}
ApiQuaternion::ApiQuaternion() {}

void *graphicsDevice;
Matrix4 identity;
static int meshes, motions, requests, releases, shaderStarts, statusChecks;
static unsigned char animation[32];

int checkModelResource(void *) { return 1; }
int checkModelResource(void *, int mode) { assert(mode == 1); return 1; }
int LegacyModel::close(int) { assert(false); return 0; }
void releaseLegacyInstance(LegacyModel *) { assert(false); }

extern "C" int _strnicmp(const char *a, const char *b, unsigned n)
{
    return strncasecmp(a, b, n);
}

extern "C" void GlobalMemoryStatus(struct MemoryStatus *) { ++statusChecks; }
unsigned releaseGraphicsResource(void *p) { assert(p); ++releases; return 0; }
unsigned GraphicsBuffer::Release() { ++releases; return 0; }
int Model::initShaders() { ++shaderStarts; return 1; }
ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}

// Stand in for the asynchronous media queue. A second poll supplies the file.
ArchiveIndex::ArchiveIndex() {}
ArchiveIndex::~ArchiveIndex() {}
MediaArchive::MediaArchive() {}
MediaArchive::~MediaArchive() {}
int MediaArchive::open(const char *path)
{
    assert(!std::strcmp(path, "D:\\media\\m.con"));
    return 1;
}

void *MediaArchive::readEntry(const char *name, unsigned *size)
{
    if (!step) {
        ++requests;
        step = 1;
        return 0;
    }
    step = 0;
    *size = 32;
    resourcePool.allocate(&retained, *size);
    if (name == modelFiles[2].mesh)
        ++meshes;
    else
        ++motions;
    return retained;
}

int Model::loadMesh(const unsigned char *bytes)
{
    assert(bytes && this == modelResources[2].model);
    skeleton = modelPool.acquireSkeleton();
    boneCount = 2;
    groups[0].primary = this;
    groups[0].secondary = this;
    groups[0].indices = this;
    static GraphicsBuffer buffer;
    groups[0].bufferCount = 1;
    groups[0].buffers[0] = &buffer;
    return 1;
}

float apiLength3(const ApiVector3 *v)
{
    return std::sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static void testCloth()
{
    ModelAttachment &cloth = activeCloth[0];
    assert(cloth.device == graphicsDevice && activeCloth[1].device == graphicsDevice);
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
        groups[0].vertexCount = groups[1].vertexCount = 1;
        bones[0].name[0] = bones[1].name[0] = 'X';
    }
    assert(!modelPool.acquireGroups() && !modelPool.acquireSkeleton());
    for (int i = 0; i < 20; ++i) {
        modelPool.releaseGroups(modelPool.groups[i]);
        modelPool.releaseSkeleton(modelPool.skeletons[i]);
        assert(modelPool.groups[i][1].vertexCount && modelPool.skeletons[i][1].name[0] == 'X');
    }
}

static int countDrawNodes()
{
    int count = 0;
    for (ModelDrawNode *node = &drawHead; node != &drawTail; node = node->previous) {
        assert(node->previous->next == node && node->sortKey <= node->previous->sortKey);
        assert(++count < 64);
    }
    return count;
}

static void testSubmission(ModelLighting &actor)
{
    initModelDrawList();
    assert(countDrawNodes() == 17 && !modelDrawRequests && lastModelId == -1);
    primaryView.viewProjection = secondaryView.viewProjection = identity;
    secondaryView.viewProjection.elements[2][2] = 3;
    saveModelProjection();
    gameFlags = GamePaused;
    primaryView.viewProjection.elements[2][2] = 5;
    activeView = &secondaryView;
    saveModelProjection();
    assert(activeView == &primaryView && modelProjection[0].elements[2][2] == 1);
    assert(modelProjection[1].elements[2][2] == 3);
    actor.position = {1, 10, 1024, 1};
    actor.transform = identity;
    actor.transform.rows[3].y = 24;
    actor.localMin = {-1, -2, -3, 1};
    actor.localMax = {4, 5, 6, 1};
    renderFrame = 10;
    screenFadeAlpha = 128;
    assert(drawModel(&actor, 2) == -1 && !modelDrawRequests);
    screenFadeAlpha = 0;
    actor.flags |= 0x1000;
    gameFlags = SplitScreen;
    assert(drawModel(&actor, 2) == -1 && skippedModels == 1 && modelDrawRequests == 1);
    assert(actor.requestedFrame == 10 && !actor.submittedFrame && !(actor.flags & 0x1000));
    assert(actor.worldMin.y == 22 && actor.worldMax.y == 29);
    actor.motionFlags = 0;
    assert(drawModel(&actor, 2) == 4 && actor.submittedFrame == 10);
    assert(actor.worldMin.y == 8 && actor.worldMax.z == 1030);
    assert(actor.sortKey == 0x40000000 + 73*4 && (actor.flags & 0x300) == 0x300);
    assert(drawModel(&actor, 2) == 4 && modelDrawRequests == 3 && countDrawNodes() == 18);

    ModelLighting prop = {};
    prop.modelId = 94;
    prop.format = NewModel;
    assert(drawModel(&prop, 0x7000) == 0);
    assert(prop.drawMode == 0x1002 && prop.sortKey == 0x10000000 + 94*4);
    attachModel(&prop, &actor, 3, 2);
    assert(prop.parent == &actor && prop.parentJoint == 3 && prop.attachmentMode == 2);
    setModelLights(&prop, 1, 2, 3, 4, 8);
    setModelLights(&prop, 4, 3, 2, 1, 7);
    assert(prop.nearest[0] == 4 && prop.nearest[3] == 1 && prop.ambientIndex == 8);
    ModelDrawNode end = {};
    end.drawType = 2;
    assert(submitModelNode(&end, 0x2000) && end.previous == &layerMarkers[3]);
    assert(countDrawNodes() == 20);
    initModelDrawList();
    assert(countDrawNodes() == 17 && !skippedModels && !modelDrawRequests);
    gameFlags = 0;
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
    assert(!resource.open(graphicsDevice, modelFiles[2].mesh));
    assert(meshCache.phase == 2 && !meshCache.head && requests == 1);
    assert(resource.open(graphicsDevice, modelFiles[2].mesh));
    assert(meshCache.head->source == &resource && !meshCache.head->data);
    assert(resource.bones[1].adjustment.w == 30000 && resource.baseSpeed == 0.5f);
    assert(!resource.loadMotion(modelFiles[2].motion, 0));
    assert(resource.loadMotion(modelFiles[2].motion, 0));
    assert(resource.animation && motionCache.head->data == resource.animation);
    assert(loadActorModel(&actor, 2, 0));
    assert(meshCache.head->references == 2 && motionCache.head->references == 2);
    assert(requests == 2 && shaderStarts == 1 && statusChecks == 5);
    assert(actor.motion == resource.animation);
    assert(meshes == 1 && motions == 1);
    assert(actor.jointCount == 31 && actor.joints && actor.motionFlags == NoMotion);
    assert(actor.joints[33].flags == 0 && actor.lightScale.x == 128);
    assert(actor.renderFlags == 15 && actor.flags == 6 && actor.lightIndex == 1);
    Model *instance = actor.instance;
    assert(instance != &resource && instance->groups == resource.groups);
    assert(instance->attachments[0] != resource.attachments[0]);
    assert(instance->attachments[0]->vertexCount == 3);
    for (int i = 0; i < 4; ++i)
        assert(actor.channels[i]->index == i && actor.channels[i]->data == &resource);
    testSubmission(actor);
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
    assert(modelPool.acquireAttachment() == &modelPool.attachments[1]);
    assert(resource.attachments[0]->vertexCount == 3);
    resource.close();
    assert(!meshCache.head && !resource.groups && releases == 4);

    Model extra;
    assert(!motionCache.load("Second.v2", &extra));
    assert(motionCache.load("Second.v2", &extra));
    assert(motionCache.head->next && motionCache.head->next->source == &extra);
    Model alias;
    assert(motionCache.load("sEcOnD", &alias));
    assert(alias.animation == extra.animation && motionCache.head->next->references == 2);
    motionCache.release(&alias, 0);
    assert(motionCache.head->next->references == 1);
    extra.closeMotion();
    assert(!motionCache.head->next && !extra.animation);
    resource.closeMotion();
    assert(!motionCache.head && !resource.animation);
    for (unsigned char bits : bitmap)
        assert(!bits);
}

int main()
{
    for (int i = 0; i < 4; ++i)
        identity.elements[i][i] = 1;
    graphicsDevice = &identity;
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
    testCloth();
}
