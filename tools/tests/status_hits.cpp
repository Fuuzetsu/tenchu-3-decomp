#include "item_manager.h"

static void trapEscape()
{
    for (int pal : {0, 1}) {
        for (int rate : {1, 2, 5}) {
            resetHit();
            gameFlags = pal ? Timing50Hz : 0;
            Actor *target = rate == 2 ? &first : &player;
            actions[89] = trappedAction;
            setActorAction(target, 89);
            target->impact.source = &second;
            second.damageFlags = 0xa0000;
            target->pressedButtons = rate == 1 ? 0 : ButtonX;
            target->updateAction(target);
            int ticks = pal ? 300 : 360;
            assert(target->animation == 54 && target->trapTime == ticks && cutJoint == 24);
            channels = 1;
            for (int frame = 1; frame <= ticks / rate; ++frame) {
                hitVoice = 0;
                assert(target->action == 89);
                target->updateAction(target);
                assert(hitVoice == (frame % (pal ? 85 : 100) ? 0 : 8));
                assert(target->trapTime == ticks - frame * rate);
            }
            assert(target->action == 3 && channels == 2);
        }
    }
}

static void barrierHits()
{
    for (int action : {68, 92}) {
        for (bool airborne : {false, true}) {
            resetHit();
            WorldItem contact = {};
            contact.damageFlags = 0x8f0020;
            contact.category = 10043;
            actions[68] = barrierHitAction;
            actions[92] = timedBarrierHitAction;
            setActorAction(&first, action);
            first.impact.source = &contact;
            first.stateFlags = airborne ? 0x200 : 0;
            first.updateAction(&first);
            assert(first.previousHealth == first.health && hitChannels == 4);
            if (airborne) {
                assert(first.phase == 3 && first.impact.source == &first && first.animation == 29);
                assert(first.impact.landing == landFromHit && first.postAction == moveLaunchedActor);
                assert(first.dropSpeed == 6 && first.launchHeading == first.lighting.rotation.y);
                continue;
            }
            assert(first.phase == 1 && first.animation == 162);
            first.flags |= AnimationEnded;
            first.updateAction(&first);
            assert(first.phase == 2 && first.animation == 163);
            if (action == 92) {
                first.updateAction(&first);
                assert(first.action == 92);
                contact.areaEffect.remaining = -1;
            } else {
                first.lighting.lastFrame = 10;
                first.lighting.motionFrame = 8;
                first.contactType = 1;
                first.source = &contact;
                first.updateAction(&first);
                assert(!first.repeatHit);
                first.lighting.motionFrame = 9;
                first.updateAction(&first);
                assert(first.repeatHit);
                first.flags |= AnimationEnded;
                first.updateAction(&first);
                assert(!first.repeatHit && first.animation == 163 && hitVoice == 8);
                first.source = nullptr;
                first.impact.category = 10059;
                first.flags |= AnimationEnded;
                first.updateAction(&first);
                assert(!first.impact.category && first.phase == 2);
                first.flags |= AnimationEnded;
            }
            first.updateAction(&first);
            assert(first.action == 3);
        }
    }
}

static void statusHits()
{
    trapEscape();
    barrierHits();
    for (int pal : {0, 1}) {
        for (int effect : {1, 2}) {
            for (Actor *target : {&first, &player}) {
                for (bool lethal : {false, true}) {
                    resetHit();
                    actions[69] = timedDamageAction;
                    actions[91] = sourcedDamageAction;
                    playerStatus[0] = 17;
                    gameFlags = pal ? Timing50Hz : 0;
                    assert(!checkActorEffect(target));
                    target->effectSource = &second;
                    target->effectFlags = effect;
                    target->health = lethal ? 5 : 100;
                    target->flags = GuardActive;
                    assert(!checkActorEffect(target));
                    target->flags = 0;
                    target->stateFlags = 0x4000000;
                    assert(!checkActorEffect(target));
                    target->action = 100;
                    assert(checkActorEffect(target) == 4 && target->action == (effect == 2 ? 91 : 69));
                    assert(target->effectDelay == (pal ? 75 : 90) * effect && !checkActorEffect(target));
                    target->updateAction(target);
                    assert(target->health == (lethal ? 0 : 95) && target->phase == 1);
                    assert(target->animation == (effect == 2 ? (lethal ? 178 : 5) : 177));
                    assert(hitChannels == 2 && healthCalls == (target == &first));
                    assert(playerStatus[0] == (target == &first ? 17 : 33));
                    if (effect == 1) {
                        target->flags |= AnimationEnded;
                        target->updateAction(target);
                        assert(target->animation == 178 && target->phase == 2);
                    }
                    target->flags |= AnimationEnded;
                    target->updateAction(target);
                    if (lethal) {
                        assert(target->action == 24 && target->animation == 180 && target->cameraMode == 52);
                    } else {
                        if (effect == 1) {
                            assert(target->animation == 179 && target->phase == 3);
                            target->flags |= AnimationEnded;
                            target->updateAction(target);
                        }
                        assert(target->action == 3 && !(target->flags & AnchorsSet));
                    }
                }
            }
        }
    }
}
