#include "bs04_actions.h"
#include "ground_effects.h"
#include "kim_to.h"
#include "replay_effects.h"
#include "wind.h"

static int sparks, gusts, stops, shots, aimed;
static KimTo spin;
void idleActor(Actor *) {}
void stepAttackChain(Actor *current)
{
    assert(current->attack.animation == 116 && current->attack.readInput == idleActor);
    assert(current->attack.window && current->attack.window == current->attack.nextWindow);
    ++current->phase;
}
void turnTowardTargetAtRate(Actor *current, float speed)
{
    assert(current == &actor && (speed == 0.03f || speed == 0.1f));
    ++aimed;
}
void fireBs04Shot(Actor *current, int joint)
{
    assert(current == &actor && joint == (shots % 2 ? 19 : 15));
    ++shots;
}
Task *createHitSpark(Vec4 *)
{
    ++sparks;
    return nullptr;
}
void createGust(const Vec4 *center, float strength, float radius, float radiusStep)
{
    assert(center->y == actor.position.y - 125);
    assert(strength == 7.5f && radius == 200 && radiusStep == 12);
    ++gusts;
}
Task *createKimTo(ModelLighting *model)
{
    assert(model == &actor.lighting);
    return &spin;
}
void stopKimTo(KimTo *effect)
{
    assert(effect == &spin);
    ++stops;
}

static void bs04Attacks()
{
    for (bool pal : {false, true}) {
        for (bool blocked : {false, true}) {
            reset();
            gameFlags = pal ? Timing50Hz : 0;
            sparks = aimed = 0;
            bs04Charge(&actor);
            assert(actor.animation == 120 && (actor.flags & GuardActive));
            actor.flags |= AnimationEnded;
            bs04Charge(&actor);
            assert(actor.animation == 121 && actor.damage == 20);
            int pause = pal ? 75 : 90;
            for (int i = 1; i < pause; ++i)
                bs04Charge(&actor);
            assert(actor.phase == 2 && !aimed);
            if (blocked)
                actor.flags |= MovementBlocked;
            int steps = blocked ? 11 : (pal ? 26 : 31);
            for (int i = 0; i < steps; ++i)
                bs04Charge(&actor);
            assert(actor.animation == 122 && actor.phase == 4 && turns == pause && aimed == steps);
            assert(actor.movement.z == -30 * steps && !(actor.flags & AttackActive));
            assert(!!(actor.flags & GuardActive) == blocked);
            assert(sparks == 2 * (1 + (steps - 1) / (pal ? 4 : 5)));
            actor.flags |= AnimationEnded;
            bs04Charge(&actor);
            assert(actor.action == 3 && !(actor.combatFlags & InhibitPatrolAction));
        }

        for (int route : {0, 1, 2}) {
            reset(true);
            gameFlags = pal ? Timing50Hz : 0;
            type.eventLists = bs04Events;
            directional = route != 1;
            actor.buttons = route ? RightTrigger : 0;
            shots = aimed = 0;
            selectBs04Attack(&actor);
            if (route < 2) {
                assert(actor.updateAction == bs04Strike && played == bs04Events[8]);
                continue;
            }
            assert(actor.updateAction == bs04Volley && played == bs04Events[11]);
            assert(actor.animation == 123 && !shots);
            actor.flags |= AnimationEnded;
            int steps = pal ? 51 : 61;
            for (int i = 0; i < steps; ++i) {
                bs04Volley(&actor);
                assert(shots == (i / 10 + 1) * 2);
            }
            assert(aimed == steps && actor.animation == 125 && actor.phase == 4);
            actor.flags |= AnimationEnded;
            bs04Volley(&actor);
            assert(actor.action == 3);
        }

        reset();
        gameFlags = pal ? Timing50Hz : 0;
        type.eventLists = bs04Events;
        sparks = gusts = stops = 0;
        bs04Whirl(&actor);
        assert(actor.animation == 117 && (actor.flags & GuardActive));
        actor.lighting.frame = 58;
        bs04Whirl(&actor);
        assert(actor.enemyEffects[3] == &spin);
        actor.flags |= AnimationEnded;
        int windup = pal ? 50 : 60;
        int slide = pal ? 26 : 31;
        for (unsigned pass : {1u, 2u}) {
            for (int i = 0; i < windup + slide - 1; ++i) {
                actor.lighting.frame = i;
                bs04Whirl(&actor);
                if (i == windup - 1)
                    assert(actor.phase == 3 && actor.attack.timer == 1);
            }
            assert(actor.attack.whirlPass == pass && actor.phase == (pass == 1 ? 2 : 4));
        }
        assert(actor.animation == 119 && turns == 2 * windup && played == bs04Events[10]);
        assert(actor.movement.z == -2 * slide * (pal ? 24 : 20));
        assert(!(actor.flags & (GuardActive | AttackActive)) && gusts == (pal ? 10 : 8));
        actor.lighting.frame = 89;
        bs04Whirl(&actor);
        assert(!stops && sparks);
        ++actor.lighting.frame;
        bs04Whirl(&actor);
        assert(stops == 1 && !actor.enemyEffects[3]);
        actor.flags |= AnimationEnded;
        bs04Whirl(&actor);
        assert(stops == 1 && actor.action == 3);
    }
}
