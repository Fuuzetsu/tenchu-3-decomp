#pragma once

#include "enemy_behavior.h"

// A command may set immediate buttons, stored input or a queued action.
// Queued actions 57 to 59 are character-specific. See applyEnemyInput.
void queueFacingAction57(Actor *actor, unsigned *cmd);
void prepareFacingFollowup(Actor *actor, unsigned *cmd);
void chooseBs16Special(Actor *actor, unsigned *cmd);
void holdBossSpecial(Actor *actor, unsigned *cmd);
void prepareBs17Followup(Actor *actor, unsigned *cmd);
void jumpIntoBs01Attack(Actor *actor, unsigned *cmd);
void prepareBs01Action20(Actor *actor, unsigned *cmd);
void prepareBs01Finisher(Actor *actor, unsigned *cmd);
void tryBs01LowHealthSpecial(Actor *actor, unsigned *cmd);
void rollBs02Attack(Actor *actor, unsigned *cmd);
void rollBs02ForwardAttack(Actor *actor, unsigned *cmd);
void startBs02BackAttack(Actor *actor, unsigned *cmd);
void pressBs02Special(Actor *actor, unsigned *cmd);
void queueBs02Action58(Actor *actor, unsigned *cmd);
void pressBs02Grab(Actor *actor, unsigned *cmd);
void startBossAction57(Actor *actor, unsigned *cmd);
void startBossAction58(Actor *actor, unsigned *cmd);
void prepareBs04Attack(Actor *actor, unsigned *cmd);
void prepareBossAction19(Actor *actor, unsigned *cmd);
void prepareBossAction20(Actor *actor, unsigned *cmd);
void startBossSpecial(Actor *actor, unsigned *cmd);
void startBossAttack(Actor *actor, unsigned *cmd);
void chooseBs06Attack(Actor *actor, unsigned *cmd);
void beginBossFollowup(Actor *actor, unsigned *cmd);
void startFacingAction58(Actor *actor, unsigned *cmd);
void queueFacingAction58(Actor *actor, unsigned *cmd);
void prepareAction59Followup(Actor *actor, unsigned *cmd);
void useBs08Item(Actor *actor, unsigned *cmd);
void startBossGrab(Actor *actor, unsigned *cmd);
void prepareDuelFollowup(Actor *actor, unsigned *cmd);
void startFacingSpecial(Actor *actor, unsigned *cmd);
void prepareDuelCombo(Actor *actor, unsigned *cmd);
void startDuelGrab(Actor *actor, unsigned *cmd);
void preparePl01Finisher(Actor *actor, unsigned *cmd);
void jumpIntoDuelAttack(Actor *actor, unsigned *cmd);
void usePl02Item(Actor *actor, unsigned *cmd);
void startBossAttackVariantZero(Actor *actor, unsigned *cmd);
void startBs13Action57(Actor *actor, unsigned *cmd);
void prepareBossSidestep(Actor *actor, unsigned *cmd);
void prepareBossBackstep(Actor *actor, unsigned *cmd);
void startBs19Special(Actor *actor, unsigned *cmd);
void pressFacingGrab(Actor *actor, unsigned *cmd);
void rollBs21Attack(Actor *actor, unsigned *cmd);
void setupBossAction20(Actor *actor, unsigned *cmd);
void setupBossAction19(Actor *actor, unsigned *cmd);
void startBossAction59(Actor *actor, unsigned *cmd);
void queueBs21Action57(Actor *actor, unsigned *cmd);
void rollBs22Attack(Actor *actor, unsigned *cmd);
void rollBs22BackAttack(Actor *actor, unsigned *cmd);
void skipBossAttack(Actor *actor, unsigned *cmd);
