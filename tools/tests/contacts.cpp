#include "body_list.h"
#include "skill_demo.h"
#include "stage.h"
#include <cassert>
#include <initializer_list>

unsigned demoFlags;
extern int contactLineCount;
static int begun, lines, traces, stageHit;

void beginContactPass() { ++begun; }
void drawWorldLine(const Vec4 *, const Vec4 *, unsigned a, unsigned b, int blend)
{
    assert(a == 0x80000000 && b == 0x801f1f1f && !blend);
    ++lines;
}

int traceStageLine(CollisionBody *body, const Vec4 *delta, CollisionResult *hit,
                   unsigned mask, unsigned flags)
{
    assert(body == &stageContact && mask == 0xffffff && !flags);
    assert(body->position.x == -3 && body->radius == 5);
    assert(delta->x == 3 && delta->y == -4 && !delta->z && delta->w == 1);
    ++traces;
    hit->count = stageHit == 1 ? 1 : 0;
    hit->point = {-1, -2, 0, 1};
    return stageHit;
}

static void place(CollisionBody &body, float z, int shape)
{
    Vec4 position = {0, 0, z, 1}, angles = {};
    initBody(&body, &position, &angles, 4, -12, 12);
    body.shape = shape;
    body.segmentStart = {-3, 0, 0, 1};
    body.segmentEnd = {0, -4, 0, 1};
}

static void checkPlayerContacts()
{
    Actor a = {}, b = {}, actor = {};
    CollisionBody first = {}, second = {};
    place(a, 0, 1);
    place(b, 0, 1);
    registerPlayer(&a, 0);
    registerPlayer(&b, 1);
    runTasks(0);
    assert(!traces && a.contact == &b && b.contact == &a);
    assert(a.source == &b && b.source == &a && a.contactType == 1 && b.contactType == 1);
    demoFlags = 1;
    int passes = begun;
    runTasks(0);
    assert(a.contact == &b && begun == passes);
    demoFlags = 0;
    controlLocks = 8;
    runTasks(0);
    assert(!a.contact && !b.contact && !a.source && !b.source && begun == passes + 1);
    controlLocks = 0;
    unregisterPlayer(1);

    place(actor, 0, 0);
    registerActor(&actor);
    stageHit = 1;
    runTasks(0);
    assert(traces == 1 && a.contact == &stageContact && stageContact.position.x == -1);
    assert(actor.source == &a && a.source == &actor && a.contactType == 0);
    // A positive return with no recorded faces does not claim the contact.
    stageHit = 2;
    runTasks(0);
    assert(traces == 2 && a.contact == &actor && actor.contactType == 1);
    actor.collisionFlags = 2;
    actor.category = 20000;
    stageHit = 0;
    runTasks(0);
    assert(!a.contact && !a.source);
    place(first, -1, 0);
    place(second, 1, 0);
    registerSecondaryBody(&first);
    registerSecondaryBody(&second);
    runTasks(0);
    assert(first.source == &a && second.source == &a && a.contact == &second);
    unregisterSecondaryBody(&first);
    unregisterSecondaryBody(&second);

    a.shape = 0;
    actor.category = 12;
    for (int shape : {1, 2, 3}) {
        actor.shape = shape;
        for (int flags : {0, 1, 4, 5}) {
            actor.collisionFlags = flags;
            runTasks(0);
            assert(a.source == &actor && a.contactType == (shape == 1 && !(flags & 4) ? 2 : 1));
            assert(actor.contact == (flags & 1 ? nullptr : &a));
        }
    }
    unregisterActor(&actor);
    unregisterPlayer(0);
}

static void checkActorContacts()
{
    Actor source = {}, target = {};
    place(source, 0, 0);
    place(target, 1, 0);
    registerActor(&source);
    registerActor(&target);
    runTasks(0);
    assert(source.source == &target && target.source == &source && !source.contactType);
    source.category = target.category = 20001;
    runTasks(0);
    assert(!source.source && !target.source);
    source.category = 10001;
    target.category = 10010;
    for (int shape : {2, 3}) {
        source.shape = shape;
        for (int flags : {0, 1, 4, 5}) {
            source.collisionFlags = flags;
            runTasks(0);
            assert(target.source == &source && target.contactType == (flags & 4 ? 1 : 2));
            assert(source.contact == (flags & 1 ? nullptr : &target));
        }
    }
    target.category = 10011;
    runTasks(0);
    assert(!target.source && !source.contact);
    target.category = 10010;
    source.shape = 1;
    source.collisionFlags = 4;
    runTasks(0);
    assert(!target.source);
    source.flags9c = 1;
    runTasks(0);
    assert(target.source == &source && source.contact == &target);
    source.flags9a = 1;
    runTasks(0);
    assert(!target.source);
    target.flags9c = 1;
    runTasks(0);
    assert(target.source == &source);
    target.position.z = 500;
    runTasks(0);
    assert(!source.contact && !target.source);
    unregisterActor(&target);
    unregisterActor(&source);
}

void checkContactTask()
{
    controlLocks = 0;
    startBodyContacts();
    assert(taskCount == 3 && taskHead->next->size == 4);
    contactLineCount = 18;
    runTasks(0);
    assert(lines == 16 && begun == 1);
    contactLineCount = 0;
    checkPlayerContacts();
    checkActorContacts();
    stopBodyContacts();
    runTasks(0);
    assert(taskCount == 2 && !actorBodies && !secondaryBodies);
}
