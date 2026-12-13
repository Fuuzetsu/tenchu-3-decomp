#include "scene_leaves.h"
#include "effect_render.h"
#include "view.h"
#include <cassert>

float apiDot3(const ApiVector3 *a, const ApiVector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

ApiMatrix *apiRotateZ(ApiMatrix *out, float angle)
{
    assert(!angle);
    return apiIdentity(out);
}

unsigned pressedButtons[2];
extern float roll;
extern int effectRoll;

static void checkLeafPacket()
{
    LeafFall source = {};
    SceneLeaf leaf = {};
    leaf.owner = &source;
    leaf.flags = FreeLeaf;
    leaf.drift = 11;
    leaf.position = {10, 0, -1, 1};
    leaf.height = -60;
    leafView = {0, 0, 1, 0};
    resetEffectQueue();
    updateSceneLeaf(&leaf);
    assert(leaf.position.y == -60 && leaf.height == -59.8f);
    assert(leaf.position.x == 7 && effectCount[0] == 1);
    auto *packet = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[0];
    assert(packet[0].bits == 46 && packet[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(packet[3].bits == 45 && packet[4].bits == 0x142 && packet[5].bits == 24);
    assert(packet[22].scalar == -.5f && packet[23].scalar == 67.5f && packet[24].scalar == -1);
    assert(packet[25].bits == 0x80404040 && packet[26].scalar == .5f / 256);
    assert(packet[45].scalar == 63.5f / 256);

    leafView.z = -1;
    leaf.motion = 23;
    leaf.height = 6;
    leaf.taskFlags = TaskActive;
    effectRoll = 0;
    resetEffectQueue();
    updateSceneLeaf(&leaf);
    // Landing marks the task inactive but still queues its last quad.
    assert(!(leaf.taskFlags & TaskActive) && leaf.motion == 21 && leaf.velocity == -.8f);
    assert(effectCount[0] == 1 && packet[25].bits == 0x80101010);
}

void checkSceneLeaves()
{
    int before = taskCount, savedEffectRoll = effectRoll;
    float savedRoll = roll;
    auto savedCamera = *primaryCamera;
    roll = .5f;
    checkLeafPacket();

    primaryCamera->eye = {4, 6, 8, 1};
    primaryCamera->target = {4, 6, 108, 1};
    effectRoll = 5;
    unsigned char finished = 0;
    LeafVortex *vortex[3];
    for (int i = 0; i < 3; ++i)
        vortex[i] = createLeafVortex(&primaryCamera->target, &finished, i);
    auto *fall = createLeafFall(&primaryCamera->target, &finished);
    resetEffectQueue();
    runTasks(0);
    assert(leafView.x == 0 && leafView.y == 0 && leafView.z == 100);
    assert(taskCount == before + 4 + 342 && effectCount[0] == 342);
    assert(fall->frames == 3 && vortex[1]->position.x == 434);
    auto *first = (SceneLeaf *)vortex[0]->next;
    assert(first->owner == vortex[0] && first->motion == 11);
    assert(first->radius == 65 && first->speed == -6 && first->angle == 174);
    assert(first->height == -298.5f && first->spinFrames[2] == 65);
    effectRoll = 6;
    for (int i = 0; i < 4; ++i) {
        resetEffectQueue();
        runTasks(0);
        assert(effectCount[0] == (i == 3 ? 343 : 342));
    }
    assert(vortex[1]->position.x == 426 && vortex[1]->position.z == -142);
    assert(first->angle == 150);
    finished = 1;
    resetEffectQueue();
    runTasks(0);
    assert(!effectCount[0] && !(first->taskFlags & TaskActive));
    runTasks(0);
    assert(taskCount == before + 4 && fall->step == 99);
    runTasks(0);
    runTasks(0);
    assert(taskCount == before);
    *primaryCamera = savedCamera;
    effectRoll = savedEffectRoll;
    roll = savedRoll;
}
