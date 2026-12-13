#include "effect_render.h"
#include "ofuda_flight.h"
#include "recorded_frame.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>

extern int online, effectRoll;
extern float roll;
extern bool ofudaPass;
extern unsigned ofudaTextures;
void setTestSessionHost(bool value);

static void tick(int alternate = 0)
{
    resetEffectQueue();
    ofudaTextures = 0;
    runTasks(alternate);
}

static void stop()
{
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

static const EffectWord *packet(unsigned view, unsigned i)
{
    assert(i < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[i];
}

static void checkRing()
{
    Vec4 position = {5, 10, 200, 1}, direction = {0, 0, 2, 0};
    auto *paper = static_cast<FlyingOfuda *>(createOfuda(&position, &direction, 1));
    tick(1);
    assert(!effectCount[0] && paper->delay == 40 && !ofudaTextures);
    tick();
    assert(paper->visible && paper->ring.radius == 5 && paper->delay == 39);
    assert(paper->corners[0].y == -5 && paper->corners[1].x == 10);
    assert(paper->smoke.velocity[0].z == 1 && !paper->ring.smoke[0].velocity[0].z);
    assert(effectCount[0] == 199 && effectCount[1] == 199 && ofudaTextures == 12);
    for (int v = 0; v < 2; ++v) {
        assert(packet(v, 0)[25].bits == 0x80808080 && packet(v, 1)[25].bits == 0x30401010);
        assert(packet(v, 2)[25].bits == 0x0a808080);
        assert(packet(v, 7)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        assert(packet(v, 23)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    }
    tick();
    assert(packet(0, 23)[25].bits == 0x08401010 && paper->smoke.alpha[0] == 8);
    float start = paper->ring.angle[2];
    for (int t = 2; t < 39; ++t)
        tick();
    assert(paper->ring.radius == 50 && paper->ring.angle[2] == start);
    tick();
    assert(!paper->delay && !paper->phase && paper->ring.angle[2] != start);
    position.x += 4;
    tick();
    assert(paper->phase == 1 && paper->direction.x == 1 && paper->ring.radius == 49);
    tick();
    assert(paper->corners[0].x == -6 && paper->corners[3].x == 24 && paper->life == 190);
    advanceOfuda(&paper);
    assert(!paper && taskHead->next->update == updateOfudaEnd);
    stop();
}

static void checkSphere()
{
    Vec4 position = {0, 0, 200, 1}, direction = {0, 0, 2, 0};
    setTestSessionHost(true);
    online = 1;
    recordedEffectMask = 3;
    clearRecordedEffects();
    auto *paper = static_cast<FlyingOfuda *>(createOfuda(&position, &direction, 0));
    assert(paper->id == 2 && recordedEffectMask == 7 && longEffectCount == 1);
    assert(longEffects[0].type == 83 && longEffects[0].option == 2 && longEffects[0].value[5] == 2);
    tick();
    assert(shortEffectCount == 1 && shortEffects[0].type == 85 && shortEffects[0].value[2] == 200);
    advanceOfuda(&paper);
    assert(paper && paper->phase == 2 && shortEffects[1].type == 84);
    position.x = 100;
    tick();
    auto *sphere = paper->sphere;
    assert(sphere && !sphere->phase && sphere->center.x == 0 && shortEffectCount == 2);
    tick();
    assert(effectCount[0] == 116 && sphere->phase == 1 && sphere->arcs.life[0] == 2);
    assert(packet(0, 0)[20].scalar == 0 && packet(1, 0)[20].scalar == 200);
    assert(packet(0, 6)[25].bits == 0x64788a80 && packet(0, 42)[25].bits == 0x04788a80);
    assert(sphere->arcs.width[3][9] == 0.2f && sphere->arcs.width[3][1] == 0.85f);
    for (int i = 0; i < 40; ++i)
        tick();
    assert(sphere->age == 40 && std::abs(sphere->radius - 48) < 0.0001f && sphere->glowRadius == 0);
    assert(std::abs(sphere->slices[0].x - 12) < 0.0001f && sphere->slices[0].z == 200);
    assert(packet(0, 3)[25].bits == 0x14082680 && packet(1, 5)[25].bits == 0xa0082680);
    advanceOfuda(&paper);
    assert(!paper && sphere->closing && shortEffects[2].type == 84);
    tick();
    assert(sphere->phase == 2 && sphere->age == 40);
    tick();
    assert(shortEffectCount == 4 && shortEffects[3].type == 86 && recordedEffectMask == 3);
    assert(sphere->age == 38 && sphere->glowRadius == 4);
    for (int i = 0; i < 21; ++i)
        tick();
    assert(taskCount == 3 && taskHead->next->update == updateOfudaEnd);
    auto *falling = static_cast<FallingOfuda *>(taskHead->next);
    assert(falling->phase == 2 && falling->life > 0);
    for (int i = 0; i < 20; ++i)
        tick();
    assert(taskCount == 2);
    clearRecordedEffects();
    setTestSessionHost(false);
}

static void checkClient()
{
    Vec4 position = {4, 6, 200, 1}, direction = {0, 0, 5, 0};
    recordedEffectId = 7;
    recordedTimers[7] = 1;
    auto *paper = static_cast<FlyingOfuda *>(createOfuda(&position, &direction, 2));
    tick();
    assert(paper->phase == 1 && packet(0, 1)[25].bits == 0x30104010);
    recordedTimers[7] = 0;
    tick();
    assert(recordedTimers[7] == 300 && !paper->life && paper->phase == 3);
    assert(taskHead->next->update == updateOfudaEnd && !shortEffectCount && !longEffectCount);
    stop();
}

void checkOfuda()
{
    auto view = firstViewMatrix, projection = firstProjection;
    auto view2 = secondViewMatrix, projection2 = secondProjection;
    auto *savedFront = primaryCamera, *savedBack = secondaryCamera;
    Camera front = {}, back = {};
    primaryCamera = &front;
    secondaryCamera = &back;
    auto mask = recordedEffectMask;
    auto id = recordedEffectId;
    int savedRoll = effectRoll, session = online, timer = recordedTimers[7];
    float unit = roll;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 500;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    primaryCamera->eye = {0, 0, 0, 1};
    secondaryCamera->eye = {200, 0, 200, 1};
    gameFlags = SplitScreen;
    effectRoll = -1;
    roll = 0.5f;
    online = 0;
    ofudaPass = true;
    checkRing();
    checkSphere();
    checkClient();
    ofudaPass = false;
    gameFlags = 0;
    firstViewMatrix = view;
    secondViewMatrix = view2;
    firstProjection = projection;
    secondProjection = projection2;
    primaryCamera = savedFront;
    secondaryCamera = savedBack;
    online = session;
    effectRoll = savedRoll;
    roll = unit;
    recordedEffectMask = mask;
    recordedEffectId = id;
    recordedTimers[7] = timer;
}
