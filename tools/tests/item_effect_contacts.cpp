#include "karyu.h"

static Karyu ring;
static bool noKaryu;
static int barrierFrames, impacts, viewState;

Task *createKaryu(Vec4 *position)
{
    assert(position == &actor.position);
    ring.life = 110;
    ring.radius = 0;
    for (int i = 0; i < 8; ++i)
        ring.points[i] = {float(i), 20, 30, 1};
    return noKaryu ? nullptr : &ring;
}
void createKekkai(Vec4 *position, short duration)
{
    assert(position == &actor.position);
    barrierFrames = duration;
}
void createGunHit(Vec4 *point)
{
    assert(point->w == 1);
    ++impacts;
}
int cameraState(int player)
{
    assert(!player);
    return viewState;
}

static void checkItemEffectContacts()
{
    actor = {};
    actor.position = {10, 20, 30, 1};
    noKaryu = true;
    assert(!createKaryuContact(&actor) && !itemManager->count);
    noKaryu = false;
    auto *body = createKaryuContact(&actor);
    assert(lastSound == 0xc74 && body->owner == &actor && body->areaEffect.ring == &ring);
    body->update(body);
    assert(body->phase == 1 && body->damage == 50 && body->position.x == 10 && actorBodyCount == 1);
    int serial = body->serial;
    ring.radius = 200;
    body->update(body);
    assert(body->phase == 1 && body->position.x == 1);
    ring.radius = 201;
    body->update(body);
    assert(body->phase == 2 && body->damage == 25 && body->serial == serial);
    ring.radius = 350;
    body->update(body);
    assert(body->phase == 2);
    ring.radius = 351;
    body->update(body);
    assert(body->phase == 3 && body->serial != serial && body->position.x == 4);
    serial = body->serial;
    for (int i = 1; i <= 20; ++i) {
        body->update(body);
        assert(body->position.x == (4+i)%8);
        assert((serial != body->serial) == (i == 20));
    }
    ring.life = 1;
    body->update(body);
    assert(!actorBodyCount && !itemManager->count);

    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        body = createKekkaiContact(&actor);
        assert(body && barrierFrames == 20*hz && body->alternate == emptyTask);
        int activeFrames = 0;
        for (int i = 0; i < barrierFrames; ++i) {
            body->update(body);
            assert(actorBodyCount == 1 && body->phase == 1 && !body->damage);
            if (body->shape == 2)
                ++activeFrames;
        }
        assert(activeFrames == barrierFrames/4);
        body->update(body);
        assert(body->phase == 2 && actorBodyCount == 1);
        body->update(body);
        assert(body->phase == 3 && !actorBodyCount && body->areaEffect.remaining == -2);
        for (int i = 0; i < 4; ++i)
            body->update(body);
        assert(body->phase == 100 && itemManager->count == 1);
        body->update(body);
        assert(!itemManager->count);

        motionResult = 0;
        viewState = 0;
        Vec4 point = {0, -90, 0, 1};
        auto *shot = createRangedShot(&actor, &point);
        int steps = hz == 60 ? 17 : 14;
        float step = hz == 60 ? 60 : 72;
        for (int i = 0; i < steps; ++i) {
            shot->update(shot);
            assert(motionStep.z == -step && shot->shot.distance == (i+1)*step);
            assert(shot->phase == (i+1 == steps ? 2 : 1));
        }
        assert(actorBodyCount == 1 && lastSound == 0xc35 && shot->damage == 120);
        shot->update(shot);
        assert(motionStep.z == -step/2 && motionStep.y == step);
        motionResult = ItemHitWall;
        int before = impacts;
        shot->update(shot);
        assert(shot->phase == 100 && impacts == before+1 && lastSound == 0xc36);
        shot->update(shot);
        assert(!itemManager->count && !actorBodyCount);
        viewState = 2;
        actor.cameraSlot = &primaryCamera;
        primaryCamera->eye = {0, 0, 100, 1};
        primaryCamera->target = {};
        actor.lighting.rotation.y = 0.5f;
        shot = createRangedShot(&actor, &point);
        shot->update(shot);
        assert(motionStep.z == -step && !motionStep.x && shot->phase == 100);
        shot->update(shot);
        actor.lighting.rotation.y = 0;
        assert(!actorBodyCount && !itemManager->count);
    }
    gameFlags = 0;
}
