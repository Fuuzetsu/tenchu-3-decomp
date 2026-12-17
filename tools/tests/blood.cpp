#include "bleed.h"
#include "mission_event.h"
#include "model_draw.h"
#include "blood_effects.h"
#include "effect_surface.h"
#include "effect_render.h"
#include "recorded_frame.h"
#include "screen.h"
#include "model_motion.h"
#include "view.h"
#include "settings.h"
#include "stage_props.h"
#include <cassert>

void setTestPositionActive(bool value);

static void ground()
{
    Vec4 position = {0, 1, 200, 1}, normal = {};
    float y = 0;
    assert(!findEffectGround(&y, 0, 1, 200) && y == 100);
    assert(!findEffectSlope(&y, 0, 1, 200, &normal) && y == 100 && normal.y);
    assert(!traceEffectGround(&y, 0, 1, 200, &normal) && y == 100 && normal.y);
    assert(effectClearance(&position, 1) == 100);
    position.y = 15;
    assert(traceEffectGround(&y, 0, 15, 200, &normal) && y == 13 && normal.y == -1 && normal.w == 1);
    assert(effectClearance(&position, 1) == 10);
}

static void tick(unsigned count, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == count);
    assert(effectCount[1] == ((gameFlags & SplitScreen) ? count : 0));
}

static void stains()
{
    Vec4 position = {0, 15, 200, 1};
    clearRecordedEffects();
    gameFlags = SplitScreen;
    regionalEffectMode = 4;
    assert(!bloodEffectMode() && !createDeathEffect(&position));
    regionalEffectMode = 3;
    assert(bloodEffectMode() == 2 && !createDeathEffect(&position));
    assert(!shortEffectCount);
    regionalEffectMode = 0;
    assert(bloodEffectMode() == 1 && !createDeathEffect(&position));
    assert(shortEffectCount == 1 && shortEffects[0].type == 1 && taskCount == 2);

    gameFlags = stageSignals = missionFlags = stageLayout = 0;
    currentStage = 5;
    setTestPositionActive(true);
    auto *effect = static_cast<DeathEffect *>(createDeathEffect(&position));
    assert(effect && effect->life == 2600 && shortEffectCount == 2 && !longEffectCount);
    tick(5);
    for (int i = 0; i < 5; ++i) {
        assert(effect->center[i].y == 8 && effect->radius[i] == 18);
        auto *p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
        assert(p[0].bits == 46 && p[3].bits == 2);
        assert(p[1].bits == (i < 3 ? EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>)
                                  : EFFECT_ADDRESS(subtractTextureQuad)));
        assert(p[25].bits == (i < 3 ? 0xc8301414u : 0xc8142323u));
        assert(p[27].scalar == 0.875f && p[45].scalar == 1);
    }
    setTestPositionActive(false);
    tick(0, 1);
    setTestPositionActive(true);
    currentStage = 2;
    missionFlags = 1;
    tick(0, 1);
    currentStage = 9;
    stageLayout = 1;
    stageEventIndex = 3;
    tick(0, 1);
    stageEventIndex = 2;
    gameFlags = SplitScreen;
    tick(5, 1);
    assert(effect->life == 2599 && effect->expanding == 30);
    gameFlags = 0;
    tick(5);
    assert(effect->radius[0] == 20.5f && effect->expanding == 29);
    for (int i = 0; i < 29; ++i)
        tick(5);
    assert(!effect->expanding);
    float radius = effect->radius[0];
    for (int i = 2569; i > 0; --i) {
        tick(5);
        assert(effect->life == i-1 && effect->radius[0] == radius);
        assert(effect->alpha == (i < 100 ? i : 100));
    }
    tick(0);
    tick(0);
    assert(taskCount == 2);

    currentStage = 0;
    stageLayout = 2;
    startDeathEffect(&position);
    tick(5);
    effect = static_cast<DeathEffect *>(taskHead->next);
    assert(effect->center[0].y == 15 && effect->normal[0].y == 1);
    stageSignals = EndStage;
    tick(0);
    tick(0);
    assert(taskCount == 2);
    setTestPositionActive(false);
    missionFlags = stageSignals = stageLayout = stageEventIndex = 0;
}

static void checkSpray();
static void checkBleed();

void checkBloodEffects()
{
    ground();
    stains();
    checkSpray();
    checkBleed();
}

static bool hitWall;
void setTestWall(bool enabled) { hitWall = enabled; }

int traceSunRay(CollisionBody *body, const Vec4 *delta, CollisionResult *hit);
int traceBodyFiltered(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags, int strict)
{
    if (mask == 0xffffff && flags == 16 && !strict)
        return traceSunRay(body, delta, hit);
    if (mask == 0xffffff && flags == 0x800000 && !strict) {
        assert(body->radius == 30 && delta->z < 0);
        return hitWall;
    }
    assert(body->radius == 40 && mask == 0x40000 && flags == 0x200050 && !strict);
    if (hitWall) {
        hit->point = {1, 2, 200, 1};
        hit->face.normal = {1, 0, 0, 0};
        hit->face.storedNormal = {0, 0, 1, 0};
    }
    return hitWall;
}

ApiVector4 *apiNormalize4(ApiVector4 *out, const ApiVector4 *in)
{
    float length = squareRoot(in->x*in->x + in->y*in->y + in->z*in->z + in->w*in->w);
    assert(length);
    *out = ApiVector4(in->x/length, in->y/length, in->z/length, in->w/length);
    return out;
}

static void checkSpray()
{
    static Actor actor;
    static JointPose pose;
    actor.playerIndex = 1;
    actor.lighting.joints = &pose;
    pose.world = identity;
    pose.world.rows[3] = {0, 6, 200, 1};
    setTestPositionActive(true);
    currentStage = 5;
    gameFlags = SplitScreen;
    createBloodMarks();
    assert(bloodMarks && bloodMarks->priority == 9299 && !bloodMarks->latest);
    clearRecordedEffects();
    Vec4 direction = {0, 0, 4, 0};
    createCutEffect(&actor, &actor.lighting, 0, &direction, 10);
    assert(direction.z == 1 && longEffectCount == 1 && !shortEffectCount);
    assert(!longEffects[0].type && longEffects[0].option == 1 && longEffects[0].value[2] == 32767);
    assert(longEffects[0].value[4] == 10 && taskCount == 5);
    auto *streams = static_cast<CutStreams *>(bloodMarks->next);
    auto *spray = static_cast<CutSpray *>(streams->next);
    assert(streams->group == 3 && spray->group == 3);
    assert(streams->life == 240 && spray->life == 240 && spray->direction.z == 1.6f);
    tick(45);
    assert(spray->timer[0] == 20 && spray->alpha[0] == 100);
    assert(streams->size[0] == 22.5f && spray->size[0] == 20);
    auto *p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[5];
    assert(p[25].bits == 0xc8600000 && p[27].scalar == 32.5f/256);
    assert(p[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    tick(45);
    assert(spray->landed && bloodMarks->latest == 1);
    BloodMark &floor = bloodMarks->mark[1];
    assert(floor.surface == BloodGround && floor.position.y == 10 && floor.normal.y == -1);
    tick(51);
    assert(floor.position.y == -2 && floor.life == 2499 && floor.alpha == 90);
    assert(bloodMarks->latest == 1 && spray->alpha[0] == 98 && streams->alpha[0] == 92);
    actor.lighting.renderFlags = 0x400;
    tick(6);
    tick(6);
    assert(taskCount == 3);

    actor.lighting.renderFlags = 0;
    createForwardCut(&actor, &actor.lighting, 0, 1);
    hitWall = true;
    tick(51);
    tick(51);
    assert(bloodMarks->latest == 2);
    BloodMark &wall = bloodMarks->mark[2];
    assert(wall.surface == BloodWall && wall.ground == 10);
    assert(wall.normal.x == 1 && !wall.normal.z && wall.normal.w == 1);
    wall.corners[0][0] = {1, 2, 3, 1};
    tick(57);
    assert(bloodMarks->latest == 3 && wall.phase == 1 && absoluteValue(wall.drift[0].y - 0.09f) < 0.0001f);
    // Overlapping triples of (1, 2, 3, 1, 2) give a normalized (-1, -1, -1) axis.
    assert(absoluteValue(wall.corners[0][1].x - 6.196152f) < 0.001f);
    hitWall = false;
    actor.lighting.renderFlags = 0x400;
    tick(18);
    tick(18);
    assert(taskCount == 3);
    for (int i = 0; i < 31; ++i)
        addBloodMark(&pose.world.rows[3], &wall.normal, 10, BloodGround);
    assert(bloodMarks->latest == 2 && wall.surface == BloodGround && !wall.phase);
    tick(192);
    assert(wall.phase == 1 && wall.life == 2499);
    wall.life = 2;
    tick(192);
    assert(wall.life == 1 && wall.alpha == 2);
    tick(186);
    assert(!wall.life && !bloodMarks->active[2]);
    stageSignals = EndStage;
    tick(0);
    tick(0);
    assert(!bloodMarks && taskCount == 2);
    setTestPositionActive(false);
    gameFlags = stageSignals = 0;
}

static void checkBleed()
{
    static Actor actor;
    static JointPose pose[12];
    auto *model = &actor.lighting;
    model->joints = pose;
    model->jointCount = 12;
    model->submittedFrame = renderFrame;
    pose[0].world = identity;
    pose[0].world.rows[3] = {0, 5, 200, 1};
    Vec4 point = {1, 2, 3, 0}, direction = {1, 0, 0, 0};
    Camera front = {}, back = {};
    front.target.z = 1;
    back.target.y = 1;
    Camera *savedPrimary = primaryCamera, *savedSecondary = secondaryCamera;
    primaryCamera = &front;
    secondaryCamera = &back;
    gameFlags = SplitScreen;
    eventCut = 12;
    regionalEffectMode = 4;
    assert(!createBleed(model, 0, &point, &direction, 0));
    regionalEffectMode = 3;
    auto *emitter = static_cast<Bleed *>(createBleed(model, 0, &point, &direction, 0));
    assert(emitter && emitter->life == 50 && emitter->group == 17);
    tick(10);
    assert(emitter->position.z == 203 && emitter->position.w == 1 && emitter->strips[0].timer == 15);
    assert(emitter->drops.size[0] == 7.5f && emitter->drops.timer[0] == 20);
    tick(13);
    for (int view = 0; view < 2; ++view) {
        auto *strip = EFFECT_WORDS(view);
        assert(strip[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        auto *drop = strip + EFFECT_OFFSETS(view)[3];
        assert(drop[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        assert(strip[25].bits == 0xa0600000 && drop[25].bits == 0xa0600000);
        assert(drop[26].scalar == 32.5f / 256);
    }
    assert(EFFECT_WORDS(0)[23].scalar != EFFECT_WORDS(1)[23].scalar);
    model->submittedFrame = renderFrame - 1;
    tick(0);
    assert(emitter->life == 47);
    model->submittedFrame = renderFrame;
    for (int frame = 4; frame <= 50; ++frame)
        tick(frame <= 15 ? 13 : frame <= 20 ? 10 : 0);
    tick(0);
    tick(0);
    assert(taskCount == 2);

    regionalEffectMode = 0;
    gameFlags = 0;
    emitter = static_cast<Bleed *>(createBleed(model, 0, &point, &direction, 12));
    assert(emitter->cut == 12 && emitter->group == 3);
    emitter->source = &pose[0].world.rows[3];
    for (int frame = 1; frame <= 8; ++frame) {
        tick(frame < 4 ? 0 : frame < 8 ? 10 : 13);
        assert(emitter->life == 50 - frame / 4 && emitter->position.z == 200);
    }
    ++eventCut;
    tick(0);
    tick(0);
    assert(taskCount == 2);
    createJoint11Bleed(model, 1);
    emitter = static_cast<Bleed *>(taskHead->next);
    assert(emitter->joint == 11 && emitter->offset.z == -8.5f && emitter->flags == 1);
    model->renderFlags = 0x400;
    tick(0);
    tick(0);
    assert(taskCount == 2);
    eventCut = 0;
    primaryCamera = savedPrimary;
    secondaryCamera = savedSecondary;
}
