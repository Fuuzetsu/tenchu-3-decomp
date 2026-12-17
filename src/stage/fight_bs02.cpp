#include "boss_decisions.h"

// The linker folds this slot with the other empty callbacks.
void skipBossAttack(Actor *, unsigned *)
{
}

unsigned fightBs02(Actor *actor)
{
    unsigned short item;
    int action, inFront;
    BossTacticTables active;
    active.choice = 0;
    active.movement = 0;
    active.attack = 0;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        switch (actor->enemyTarget->type->character) {
        default:
            USE_TACTICS(bs02Tactics1);
            break;
        case 26:
            USE_TACTICS(bs02Tactics2);
            break;
        case 27:
            USE_TACTICS(bs02Tactics3);
        }
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase <= 40 &&
            actor->targetDistance > 450.0f && !actor->emergencyItem)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            if (actor->type->character != 25 && !actor->emergencyItemChosen) {
                discardItem(ItemCodeBase + 3, &actor->bag);
                if (!actor->emergencyItem) {
                    // For positive max health the first test covers the entire
                    // second band. A failed roll never gets a second chance here.
                    if (actor->health < actor->maxHealth * 0.3f) {
                        if (randomBelow(100) > 50) {
                            actor->emergencyItem = 1;
                            actor->emergencyItemChosen = 1;
                        }
                    } else if (actor->health < actor->maxHealth * 0.2f) {
                        if (randomBelow(100) > 85) {
                            actor->emergencyItem = 1;
                            actor->emergencyItemChosen = 1;
                        }
                    }
                }
            }
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 0, 340.0f);
            break;
        case 10:
            if (actor->emergencyItem) {
                item = ItemCodeBase + 3;
                if (actor->targetDistance >= 450.0f) {
                    finishActorAction(actor, 69);
                    actor->flags &= ~ActorInEvent;
                    actor->combatFlags &= ~InhibitPatrolAction;
                    actor->enemyItemCode = item;
                    addItem(item, &actor->bag, 1);
                    useEnemyItem(actor);
                    actor->emergencyItem = 0;
                    break;
                }
                if (actor->flags & MovementBlocked) {
                    if (!(actor->flags & 32)) {
                        FACE_OPPONENT();
                        if (randomInt() & 1) {
                            if (actor->targetDistance <= 4.0f)
                                actor->queuedInput = 0x200;
                        } else {
                            actor->queuedInput = 4;
                        }
                    }
                } else {
                    FACE_OPPONENT();
                    actor->queuedInput = 0x20000;
                }
                break;
            }
            TURN_BEFORE_CHOICE(inFront)
            if (defenderFlags & 0x800000) {
                if (randomBelow(100) > 60) {
                    cmd = 0x40000000;
                    break;
                }
                actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;
                actor->behaviorPhase = 30;
                actor->behaviorTimer = gameFlags & Timing50Hz ? 100 : 120;
                break;
            }
            action = selectRangeTactic(actor, active.choice, 360.0f, 450.0f);
            actor->behaviorPhase = action ? 40 : 12;
            break;
        case 12:
            action = selectRangeTactic(actor, active.movement, 360.0f, 450.0f);
            startEnemyTactic(actor, action, 30);
            SELECT_DISTANCE_ACTION()
            break;
        case 40:
            action = selectRangeTactic(actor, active.attack, 360.0f, 450.0f);
            switch (action) {
            case 0: rollBs02Attack(actor, &cmd); break;
            case 1: rollBs02ForwardAttack(actor, &cmd); break;
            case 2: startBs02BackAttack(actor, &cmd); break;
            case 3: pressBs02Special(actor, &cmd); break;
            case 4: actor->behaviorPhase = 41; break;
            case 5: queueBs02Action58(actor, &cmd); break;
            case 6: skipBossAttack(actor, &cmd); break;
            case 7:
                actor->queuedInput = 0x20000;
                actor->behaviorPhase = 45;
                break;
            case 8: actor->behaviorPhase = 50; break;
            case 9: pressBs02Grab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 45:
            if (actor->flags & 32)
                break;
            actor->behaviorPhase = 41;
            break;
        case 50:
            if (actor->targetDistance < 250.0f) {
                actor->behaviorPhase = 51;
                actor->behaviorTimer = 0;
                break;
            }
            cmd = Up;
            break;
        case 51:
            cmd = Down;
            if (actor->behaviorTimer++ < (gameFlags & Timing50Hz ? 50 : 60))
                break;
            startBs02BackAttack(actor, &cmd);
            break;
        case 20:
            TRACK_DURING_MOVEMENT()
            break;
        case 30:
            DEFEND_DURING_MOVE(360.0f)
            break;
        case 35:
            actor->behaviorPhase = 0;
            cmd = actor->behaviorInput;
        }
    }
    return cmd;
}
