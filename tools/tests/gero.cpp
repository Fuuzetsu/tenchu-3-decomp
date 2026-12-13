#include "body_list.h"
#include "effect_render.h"
#include "gero.h"
#include "item_manager.h"
#include "model_motion.h"
#include "screen.h"
#include "view.h"
#include "wind.h"
#include <cassert>

extern int effectRoll;
void setTestWall(bool enabled);

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(!effectCount[1]);
}

static void stop()
{
    stageSignals = EndStage;
    for (int i = 0; i < 4; ++i)
        tick();
    assert(!actorBodyCount && taskCount == 2);
    stageSignals = 0;
}

static void checkContacts(Actor *actor)
{
    GeroContact *bodies[4];
    setTestWall(true);
    for (int i = 0; i < 4; ++i) {
        bodies[i] = createGeroContact(actor, 8, 0x123);
        assert(bodies[i]->owner == actor && bodies[i]->impactTime == 160);
    }
    auto *spray = bodies[3]->spray;
    auto *trail = static_cast<GeroTrails *>(bodies[3]->next);
    assert(trail->update == updateGeroTrails);
    for (int t = 0; t < 64; ++t) {
        itemManager->contactIndex = t;
        Vec4 previous = spray->position[0];
        tick();
        assert(actorBodyCount == 4 && itemManager->contactIndex == t + 4);
        for (int i = 0; i < 4; ++i) {
            auto *body = bodies[i];
            assert(body->shape == ((t + 4 - i) % 4 ? 0 : 2));
            assert(body->damage == 8 && body->damageFlags == 0x123 && body->category == 13001);
            assert(body->registered && !body->spray->landed);
            assert(body->position.y == previous.y && body->position.z == previous.z);
        }
        if (!t) {
            assert(effectCount[0] == 100 && spray->life == 65);
            assert(trail->length[0] == 15 && trail->position[0][1].z == 200);
            assert(spray->tile[4] == 0 && spray->tile[5] == 1 && spray->alpha[0] == 140);
            auto *drop = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[5];
            assert(drop[3].bits == 4 && drop[26].scalar == 160.5f / 256);
            assert(drop[25].bits == 0x8c808080);
            gameFlags = SplitScreen;
            tick(1);
            assert(effectCount[0] == 200 && spray->life == 65);
            gameFlags = 0;
        } else if (t == 1) {
            assert(trail->alpha[0] == 132 && spray->alpha[0] == 138);
            assert(spray->size[0] == 2.5f && spray->size[5] == 3.5f);
        }
    }
    assert(spray->life == 2);
    tick();
    assert(!actorBodyCount && bodies[0]->update == retireGeroContact);
    tick();
    assert(bodies[0]->phase == 1);
    tick();
    tick();
    assert(taskCount == 2);
    setTestWall(false);
}

static void checkGround(Actor *actor)
{
    auto *spray = createGeroSpray(&actor->lighting);
    tick();
    spray->position[0] = {30, 0, 200, 1};
    tick();
    assert(spray->landed && taskCount == 9);
    auto *mist = static_cast<OniMist *>(taskHead->next);
    auto *marks = static_cast<GeroMarks *>(mist->next->next->next->next);
    assert(mist->update == updateOniMist && mist->delay[0] == 20);
    assert(marks->update == updateGeroMarks && marks->height == 13 && marks->normal.y == -1);
    assert(marks->corners[0][0].y == 10 && marks->delay[5] == 75);
    tick();
    assert(marks->phase && marks->alpha == 128 && marks->tile[0] == 6);
    for (int t = 1; t <= 90; ++t) {
        tick();
        assert(marks->life == 90 - t && marks->delay[5] == 75);
        if (t == 15) {
            assert(marks->delay[0] == 60);
            auto *p = EFFECT_WORDS(0);
            assert(p[3].bits == 2 && p[25].bits == 0x80407030);
        }
        if (t == 20)
            assert(mist->phase[0] == 1 && mist->alpha[0] == 40);
        if (t == 21)
            assert(mist->size[0] == 3 && mist->alpha[0] == 39);
        if (t >= 79)
            assert(marks->alpha == 10 * (91 - t));
    }
    tick();
    tick();
    assert(taskCount == 2);

    // A zero draw from randomBelow(30) starts even the stationary
    // sixth slot at the threshold. Its four corners stay coincident.
    effectRoll = 0;
    Vec4 center = {1, 2, 200, 1}, up = {0, -1, 0, 1};
    marks = createGeroMarks(&center, &up, 13);
    tick();
    assert(effectCount[0] == 26 && marks->delay[5] == 60);
    for (int j = 0; j < 4; ++j)
        assert(marks->corners[5][j].x == 1 && marks->corners[5][j].z == 200);
    effectRoll = -1;
    stop();
}

static void checkAction(Actor *actor)
{
    ActorType type = {};
    ActorAnimation motions[120] = {};
    ActorAction actions[4] = {};
    ActionBlend blends[24] = {};
    type.actions = actions;
    actor->type = &type;
    actor->animations = motions;
    actor->actionBlends = blends;
    actor->stagePosition = {3, 8, 9, 1};
    actor->lighting.position.y = 34;
    geroAction(actor);
    assert(actor->animation == 117 && actor->phase == 1 && (actor->flags & AnchorsSet));
    actor->flags |= AnimationEnded;
    geroAction(actor);
    assert(actor->animation == 118 && actor->phase == 2);
    setTestWall(true);
    actor->flags |= AnimationEnded;
    for (int t = 1; t <= 120; ++t) {
        actor->lighting.frame = t;
        geroAction(actor);
        tick();
        assert(actor->phaseFrame == t);
        assert(actorBodyCount == t / 16 - (t > 64 ? (t - 64) / 16 : 0));
    }
    assert(actor->phase == 4 && actor->animation == 119);
    actor->flags |= AnimationEnded;
    geroAction(actor);
    assert(actor->animation == 12 && actor->action == 3 && !(actor->flags & AnchorsSet));
    assert(actor->lighting.position.x == 3 && actor->lighting.position.y == 34 && actor->lighting.position.z == 9);
    assert(!(actor->stateFlags & 0x100) && !(actor->lighting.renderFlags & 0x60000));
    stop();
    setTestWall(false);
    actor->type = nullptr;
    actor->animations = nullptr;
    actor->actionBlends = nullptr;
}

void checkGero()
{
    static ItemManager items;
    Actor actor = {};
    JointPose joints[12] = {};
    actor.lighting.joints = joints;
    actor.lighting.jointCount = 12;
    joints[10].world = joints[11].world = identity;
    joints[11].world.rows[3] = {1, 2, 200, 1};
    itemManager = &items;
    firstProjection.rows[3].z = 0.1f;
    stageWind = nullptr;
    initBodyLists();
    checkContacts(&actor);
    checkGround(&actor);
    checkAction(&actor);
    releaseBodyLists();
    firstProjection.rows[3].z = 0;
    itemManager = nullptr;
}
