#include "boss_attacks.h"
#include "combat_decisions.h"

void queueFacingAction57(Actor *actor, unsigned *)
{
    actor->queuedInput = 1;
    FACE_OPPONENT();
}

void prepareFacingFollowup(Actor *actor, unsigned *)
{
    actor->behaviorPhase = 41;
    FACE_OPPONENT();
}

void chooseBs16Special(Actor *actor, unsigned *cmd)
{
    if (actor->targetDistance <= 300.0f) {
        *cmd = LeftTrigger | ButtonX;
        actor->behaviorInput = LeftTrigger | ButtonX;
        actor->behaviorPhase = 35;
    } else {
        prepareFacingFollowup(actor, cmd);
    }
}

void holdBossSpecial(Actor *actor, unsigned *cmd)
{
    *cmd = LeftTrigger | ButtonX;
    actor->behaviorInput = LeftTrigger | ButtonX;
    actor->behaviorPhase = 35;
}

void prepareBs17Followup(Actor *actor, unsigned *)
{
    if (actor->targetDistance <= 300.0f) {
        actor->behaviorPhase = 41;
    } else {
        actor->behaviorPhase = 45;
        actor->queuedInput = 0x20000;
    }
    FACE_OPPONENT();
}

void jumpIntoBs01Attack(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonA | Up;
    actor->behaviorInput = ButtonA | Up;
    actor->behaviorPhase = 10;
    actor->attackVariant = 1;
    FACE_OPPONENT();
}

void prepareBs01Action20(Actor *actor, unsigned *)
{
    actor->queuedInput = 0x20000;
    actor->behaviorPhase = 45;
    actor->behaviorTimer = 0;
    actor->attackVariant = randomBelow(100);
}

void prepareBs01Finisher(Actor *actor, unsigned *)
{
    actor->behaviorPhase = 60;
    actor->behaviorTimer = 0;
}

void tryBs01LowHealthSpecial(Actor *actor, unsigned *cmd)
{
    if (actor->health <= actor->maxHealth * 0.4f) {
        *cmd = LeftTrigger | ButtonX;
        actor->behaviorInput = LeftTrigger | ButtonX;
        actor->behaviorPhase = 35;
    } else {
        actor->behaviorPhase = 10;
    }
    actor->behaviorTimer = 0;
}

void rollBs02Attack(Actor *actor, unsigned *cmd)
{
    int roll = randomBelow(100);
    if (roll > 60)
        actor->attackVariant = 10;
    else
        actor->attackVariant = 1;
    *cmd = ButtonX;
    actor->behaviorInput = ButtonX;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void rollBs02ForwardAttack(Actor *actor, unsigned *cmd)
{
    int roll = randomBelow(100);
    if (roll > 70)
        actor->attackVariant = 30;
    else
        actor->attackVariant = 20;
    *cmd = ButtonX | Up;
    actor->behaviorInput = ButtonX | Up;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void startBs02BackAttack(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonX | Down;
    actor->behaviorInput = ButtonX | Down;
    actor->behaviorPhase = 35;
    actor->attackVariant = 40;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void pressBs02Special(Actor *actor, unsigned *cmd)
{
    *cmd = LeftTrigger | ButtonX;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = gameFlags & Timing50Hz ? randomBelow(100) * 50 / 60 : randomBelow(100);
    FACE_OPPONENT();
}

void queueBs02Action58(Actor *actor, unsigned *)
{
    actor->queuedInput = 2;
    actor->behaviorPhase = 10;
}

void pressBs02Grab(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonB;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = gameFlags & Timing50Hz ? randomBelow(100) * 50 / 60 : randomBelow(100);
    FACE_OPPONENT();
}

void startBossAction57(Actor *actor, unsigned *)
{
    actor->queuedInput = 1;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
}

void startBossAction58(Actor *actor, unsigned *)
{
    actor->queuedInput = 2;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
}

void prepareBs04Attack(Actor *actor, unsigned *)
{
    actor->behaviorPhase = 50;
    actor->behaviorTimer = 0;
}

void prepareBossAction19(Actor *actor, unsigned *)
{
    actor->queuedInput = 0x10000;
    actor->behaviorPhase = 45;
    actor->behaviorTimer = 0;
    actor->attackVariant = randomBelow(100);
}

void prepareBossAction20(Actor *actor, unsigned *)
{
    actor->queuedInput = 0x20000;
    actor->behaviorPhase = 50;
    actor->behaviorTimer = 0;
    actor->attackVariant = randomBelow(100);
}

void startBossSpecial(Actor *actor, unsigned *cmd)
{
    *cmd = LeftTrigger | ButtonX;
    actor->behaviorInput = LeftTrigger | ButtonX;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
}

void startBossAttack(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonX;
    actor->behaviorInput = ButtonX;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void chooseBs06Attack(Actor *actor, unsigned *cmd)
{
    if (actor->targetDistance > 300.0f) {
        actor->behaviorInput = Down;
        actor->behaviorPhase = 30;
    } else {
        *cmd = ButtonX;
        actor->behaviorInput = ButtonX;
        actor->behaviorPhase = 35;
        actor->behaviorTimer = 0;
        FACE_OPPONENT();
    }
}

void beginBossFollowup(Actor *actor, unsigned *)
{
    actor->behaviorPhase = 41;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void startFacingAction58(Actor *actor, unsigned *)
{
    actor->queuedInput = 2;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void queueFacingAction58(Actor *actor, unsigned *)
{
    actor->queuedInput = 2;
    FACE_OPPONENT();
}

void prepareAction59Followup(Actor *actor, unsigned *)
{
    actor->queuedInput = 4;
    actor->behaviorPhase = 41;
    FACE_OPPONENT();
}

void useBs08Item(Actor *actor, unsigned *)
{
    unsigned short item = ItemCodeBase + 11;
    finishActorAction(actor, 69);
    actor->combatFlags &= ~InhibitPatrolAction;
    actor->enemyItemCode = item;
    addItem(item, &actor->bag, 1);
    useEnemyItem(actor);
}

void startBossGrab(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonB;
    actor->behaviorInput = ButtonB;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
}

void prepareDuelFollowup(Actor *actor, unsigned *)
{
    actor->behaviorPhase = 41;
}

void startFacingSpecial(Actor *actor, unsigned *cmd)
{
    *cmd = LeftTrigger | ButtonX;
    actor->behaviorInput = LeftTrigger | ButtonX;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void prepareDuelCombo(Actor *actor, unsigned *)
{
    actor->behaviorPhase = 50;
}

void startDuelGrab(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonB;
    actor->behaviorInput = ButtonB;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = randomBelow(100);
    FACE_OPPONENT();
}

void preparePl01Finisher(Actor *actor, unsigned *)
{
    actor->behaviorPhase = 60;
}

void jumpIntoDuelAttack(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonA | Up;
    actor->behaviorInput = ButtonA | Up;
    actor->behaviorPhase = 35;
    actor->attackVariant = 1;
    FACE_OPPONENT();
}

void usePl02Item(Actor *actor, unsigned *)
{
    actor->enemyItemCode = ItemCodeBase + 26;
    addItem(ItemCodeBase + 26, &actor->bag, 1);
    useEnemyItem(actor);
    actor->behaviorPhase = 35;
}

void startBossAttackVariantZero(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonX;
    actor->behaviorInput = ButtonX;
    actor->attackVariant = 0;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void startBs13Action57(Actor *actor, unsigned *)
{
    actor->queuedInput = 1;
    actor->attackVariant = 1;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void prepareBossSidestep(Actor *actor, unsigned *)
{
    actor->behaviorInput = randomInt() & 1 ? BlackButton | Left : BlackButton | Right;
    actor->attackVariant = 1;
    actor->behaviorPhase = 41;
    actor->behaviorTimer = 30;
    FACE_OPPONENT();
}

void prepareBossBackstep(Actor *actor, unsigned *)
{
    actor->attackVariant = 0;
    actor->behaviorPhase = 42;
    actor->behaviorTimer = 30;
    FACE_OPPONENT();
}

void startBs19Special(Actor *actor, unsigned *cmd)
{
    *cmd = LeftTrigger | ButtonX;
    actor->behaviorInput = LeftTrigger | ButtonX;
    actor->attackVariant = 1;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void pressFacingGrab(Actor *actor, unsigned *cmd)
{
    *cmd = ButtonB;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = randomBelow(100);
    FACE_OPPONENT();
}

void rollBs21Attack(Actor *actor, unsigned *cmd)
{
    int roll = randomBelow(100);
    if (roll < 45)
        actor->attackVariant = 10;
    else if (roll < 75)
        actor->attackVariant = 20;
    else
        actor->attackVariant = 30;
    *cmd = ButtonX;
    actor->behaviorInput = ButtonX;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void setupBossAction20(Actor *actor, unsigned *)
{
    actor->queuedInput = 0x20000;
    actor->behaviorPhase = 41;
}

void setupBossAction19(Actor *actor, unsigned *)
{
    actor->queuedInput = 0x10000;
    actor->behaviorPhase = 51;
}

void startBossAction59(Actor *actor, unsigned *)
{
    actor->queuedInput = 4;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
}

void queueBs21Action57(Actor *actor, unsigned *)
{
    actor->queuedInput = 1;
    actor->behaviorPhase = 10;
}

void rollBs22Attack(Actor *actor, unsigned *cmd)
{
    int roll = randomBelow(100);
    if (roll < 40)
        actor->attackVariant = 10;
    else if (roll < 65)
        actor->attackVariant = 20;
    else
        actor->attackVariant = 30;
    *cmd = ButtonX;
    actor->behaviorInput = ButtonX;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}

void rollBs22BackAttack(Actor *actor, unsigned *cmd)
{
    int roll = randomBelow(100);
    if (roll < 60) {
        roll = randomBelow(100);
        if (roll < 60)
            actor->attackVariant = 40;
        else
            actor->attackVariant = 50;
    } else {
        roll = randomBelow(100);
        if (roll < 20)
            actor->attackVariant = 60;
        else if (roll < 65)
            actor->attackVariant = 70;
        else
            actor->attackVariant = 80;
    }
    *cmd = ButtonX | Down;
    actor->behaviorInput = ButtonX | Down;
    actor->behaviorPhase = 35;
    actor->behaviorTimer = 0;
    FACE_OPPONENT();
}
