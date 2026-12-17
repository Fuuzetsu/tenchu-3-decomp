#include "boss_decisions.h"

unsigned fightBs01(Actor *actor)
{
    int action, aligned;
    unsigned cmd = 0;
    unsigned defenderFlags;
    BOSS_ENGAGEMENT();
    if (!(actor->combatFlags & InhibitPatrolAction)) {
        CHECK_AIM(1500.0f, 3);
        if (actor->behaviorPhase >= 10 && actor->behaviorPhase <= 40 && actor->targetDistance > 600.0f)
            actor->behaviorPhase = 0;
        switch (actor->behaviorPhase) {
        case 0:
            ++actor->behaviorPhase;
        case 1:
            cmd = pursueAsBoss(actor, 1, 400.0f);
            break;
        case 10:
            COUNTER_INCOMING()
            TURN_BEFORE_CHOICE(aligned)
            SIDESTEP_OR_WAIT()
            SELECT_MODE(bs01Tactics, 360.0f, 600.0f);
            break;
        case 12:
            SELECT_MOVEMENT(bs01Tactics, 360.0f, 600.0f, 30);
            SELECT_DISTANCE_ACTION()
            break;
        case 40:
            action = selectRangeTactic(actor, &bs01Tactics.attack, 360.0f, 600.0f);
            switch (action) {
            case 0: startBossAttack(actor, &cmd); break;
            case 1: prepareFacingFollowup(actor, &cmd); break;
            case 2: jumpIntoBs01Attack(actor, &cmd); break;
            case 3: prepareBs01Action20(actor, &cmd); break;
            case 4: prepareBossAction20(actor, &cmd); break;
            case 5: prepareBs01Finisher(actor, &cmd); break;
            case 6: startBossAction58(actor, &cmd); break;
            case 7: tryBs01LowHealthSpecial(actor, &cmd); break;
            case 8: startBossGrab(actor, &cmd); break;
            ATTACK_ALTERNATIVES();
            }
            break;
        BOSS_FOLLOWUP(4);
        case 45:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 46:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            if (actor->attackVariant > 30) {
                actor->queuedInput = 4;
            } else {
                actor->enemyItemCode = ItemCodeBase + 11;
                discardItem(actor->enemyItemCode, &actor->bag);
                addItem(actor->enemyItemCode, &actor->bag, 1);
                useEnemyItem(actor);
            }
            actor->attackVariant = 0;
            actor->behaviorPhase = 10;
            break;
        case 50:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 51:
            if (actor->flags & AnimationBlending)
                break;
            actor->queuedInput = 0x20000;
            ++actor->behaviorPhase;
            break;
        case 52:
            if (actor->flags & 32)
                break;
            ++actor->behaviorPhase;
        case 53:
            if (actor->flags & AnimationBlending)
                break;
            FACE_OPPONENT();
            if (actor->attackVariant > 30) {
                actor->enemyItemCode = ItemCodeBase + 18;
                discardItem(actor->enemyItemCode, &actor->bag);
                addItem(actor->enemyItemCode, &actor->bag, 1);
                useEnemyItem(actor);
            } else {
                actor->enemyItemCode = ItemCodeBase + 11;
                discardItem(actor->enemyItemCode, &actor->bag);
                addItem(actor->enemyItemCode, &actor->bag, 1);
                useEnemyItem(actor);
            }
            actor->attackVariant = 0;
            actor->behaviorPhase = 10;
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
