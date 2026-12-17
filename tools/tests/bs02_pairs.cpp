#include "bs02_actions.h"
#include "knockback.h"

static bool floorContact;
static int floorChecks, bladeEffect;

int checkBodyContacts(CollisionBody *probe, const Vec4 *delta, CollisionResult *hit,
                      unsigned mask, unsigned flags)
{
    assert(bs02CaptureActive && mask == 0x20000 && !flags);
    assert(!delta->x && delta->y == 15 && !delta->z);
    assert(probe->position.y == first.stagePosition.y - 10);
    assert(probe->position.z == first.stagePosition.z + player.radius + first.radius + 5);
    ++floorChecks;
    *hit = {};
    hit->point.y = -415;
    hit->count = floorContact;
    return floorContact;
}

void setModelEffect(ModelLighting *model, short enable, short second)
{
    assert(bs02CaptureActive && model == &player.lighting && !second);
    bladeEffect = enable;
}

static void bs02TripleHit()
{
    for (int stop : {1, 2, 3, 4}) {
        grabPair(bs02Grab, bs02Held, false, stop == 4);
        bs02Held(&first);
        assert(first.partner == &player && first.animation == 194 && player.animation == 193);
        int hit = 0;
        for (int frame : {22, 48, 50, 51, 80, 84, 85, 110, 115, 116}) {
            first.lighting.frame = frame;
            if (frame == 51 || frame == 85 || frame == 116)
                ++hit;
            surviveGrab = hit != stop;
            bs02Held(&first);
            assert(grabDamage == (hit < 3 ? 3 * hit : 16));
            if (!surviveGrab)
                break;
        }
        assert(shakes == hit);
        if (stop != 4) {
            assert(first.action == 23 && (first.flags & 0x400000));
            continue;
        }
        assert(!first.partner && first.phase == 9);
        first.flags |= AnimationEnded;
        bs02Held(&first);
        assert(first.phase == 10 && first.animation == 187 && first.knockdownTime == 150);
        assert(first.impact.landing == landFrontHit && first.dropSpeed == 4);
        player.lighting.frame = 250;
        bs02Grab(&player);
        assert(player.phase == 1);
        ++player.lighting.frame;
        bs02Grab(&player);
        assert(player.phase == 2 && hitVoice == 19);
        player.flags |= AnimationEnded;
        bs02Grab(&player);
        assert(player.action == 3 && !(player.combatFlags & 0x30040));
    }
    surviveGrab = false;
}

static void bs02LifeDrain()
{
    for (int start : {60, 93}) {
        grabPair(bs02Throw, bs02Thrown);
        player.type->eventLists = bs02Events;
        player.health = player.previousHealth = (float)start;
        player.maxHealth = 100;
        bs02Thrown(&first);
        assert(first.partner == &player && first.animation == 190);
        assert(player.shotId == 31 && first.shotId == 31);
        drainSource = &first;
        int damage = 0;
        for (int frame = 148; frame <= 376; ++frame) {
            first.lighting.frame = frame;
            bs02Thrown(&first);
            if (frame == 149 || frame == 271 || frame == 300)
                damage += 5;
            if (frame >= 345 && frame <= 374 && frame % 3 == 0)
                ++damage;
            assert(grabDamage == damage);
            int health = start + (damage > 5 ? damage - 5 : 0);
            assert(player.health == (health > 100 ? 100 : health));
        }
        assert(first.phase == 6 && damage == 25);
        assert(healthBeforeChange[0] == start && healthAfterChange[0] == player.health);
        first.flags |= AnimationEnded;
        bs02Thrown(&first);
        assert(grabDamage == 35 && first.animation == 191 && first.movement.y == 1.77f);
        first.flags |= ActorLanded;
        bs02Thrown(&first);
        assert(first.animation == 192 && first.phase == 8);
        first.flags |= AnimationEnded;
        bs02Thrown(&first);
        assert(first.animation == 41 && first.enemyDelay == 59);
        player.lighting.frame = 405;
        bs02Throw(&player);
        assert(player.partner == &first);
        ++player.lighting.frame;
        player.flags |= AnimationEnded;
        bs02Throw(&player);
        assert(!player.partner && first.cameraMode == 10 && player.action == 3);
        drainSource = nullptr;
    }
    grabPair(bs02Throw, bs02Thrown);
    player.type->eventLists = bs02Events;
    bs02Thrown(&first);
    player.action = 3;
    bs02Thrown(&first);
    assert(first.phase == 50);
    bs02Thrown(&first);
    assert(first.action == 73 && player.damageFlags == 0x8f0002);
}

static void bs02Captures()
{
    bs02CaptureActive = true;
    struct Case { int height, floor, contacts, phase; bool blocked, airborne; };
    const Case cases[] = {
        {-251, -420, 0, 6}, {-250, -420, 1, 1}, {-31, -420, 1, 1}, {-30, -420, 0, 6},
        {-150, -430, 1, 6}, {-150, -429, 1, 1}, {-150, -430, 1, 1, true},
        {-150, -420, 0, 6, false, true}
    };
    for (const Case &test : cases) {
        reset();
        floorChecks = captureCuts = shakes = bladeEffect = 0;
        grabDamage = 0;
        player.action = 38;
        first.action = 39;
        player.shotSubject = first.shotSubject = &first;
        first.shotTarget = &player;
        first.sharedAnimations = player.animations;
        first.lighting.rotation.y = 0;
        first.stagePosition.y = (float)test.floor;
        player.stagePosition.y = first.stagePosition.y + test.height;
        first.stateFlags = test.airborne ? 0x200 : 0;
        floorContact = test.blocked;
        bs02Capture(&player);
        assert(player.phase == test.phase && floorChecks == test.contacts);
        bs02CaptureVictim(&first);
        drainSource = test.phase == 6 ? &first : &player;
        bs02CaptureVictim(&first);
        if (test.phase == 6) {
            assert(grabDamage == 40 && first.phase == 3 && !player.partner);
        } else {
            assert(player.position.y == (test.blocked ? -415 : -420));
            assert(player.animation == 87 && first.animation == 88 && first.partner == &player);
            for (int frame : {14, 95, 105, 250, 261, 263, 264, 267}) {
                player.lighting.frame = frame;
                bs02Capture(&player);
                assert(shakes == (frame < 264 ? 1 : 2));
                assert(captureCuts == (frame < 95 ? 0 : 2));
                assert(bladeEffect == (frame >= 261 && frame < 267));
                assert(grabDamage == (frame < 264 ? 0 : 50));
            }
            assert(!player.partner && hitVoice == 24);
            first.flags |= AnimationEnded;
        }
        drainSource = nullptr;
        bs02CaptureVictim(&first);
        assert(first.phase == 4 && first.animation == 184 && first.knockdownTime == 120);
        player.flags |= AnimationEnded;
        bs02Capture(&player);
        assert(player.action == 3);
    }
    bs02CaptureActive = false;
}

static void bs02Pairs()
{
    bs02TripleHit();
    bs02LifeDrain();
    bs02Captures();

    reset();
    player.type->eventLists = bs02Events;
    bs02HeavyAttack(&player);
    assert(player.animation == 122 && player.phase == 1);
    player.flags |= AnimationEnded;
    bs02HeavyAttack(&player);
    assert(player.animation == 123 && player.phase == 2);
    player.flags |= AnimationEnded;
    bs02HeavyAttack(&player);
    assert(player.movement.y == 0.77f && player.phase == 3);
    player.flags |= ActorLanded;
    bs02HeavyAttack(&player);
    assert(player.animation == 124 && player.phase == 4);
    player.flags |= AnimationEnded;
    bs02HeavyAttack(&player);
    assert(player.action == 3 && lastEvent == FrameEffect);
}
