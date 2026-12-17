#include "actor_contact.h"
#include "actor_dispatch.h"
#include "actor_fall.h"
#include "arrow_fire.h"
#include "attack_selection.h"
#include "bs00_actions.h"
#include "bs01_actions.h"
#include "bs02_actions.h"
#include "bs03_actions.h"
#include "bs04_actions.h"
#include "bs05_actions.h"
#include "bs10_actions.h"
#include "bs11_actions.h"
#include "bs13_actions.h"
#include "bs16_actions.h"
#include "bs21_actions.h"
#include "bs22_actions.h"
#include "charge.h"
#include "charm_shots.h"
#include "civilian.h"
#include "combo.h"
#include "defeat.h"
#include "duel.h"
#include "em04_actions.h"
#include "em06_actions.h"
#include "em08_actions.h"
#include "em09_actions.h"
#include "em10_actions.h"
#include "em11_actions.h"
#include "em12_actions.h"
#include "em15_actions.h"
#include "em22_actions.h"
#include "em23_actions.h"
#include "em25_actions.h"
#include "enemy.h"
#include "enemy_behavior.h"
#include "enemy_combo.h"
#include "fire_breath.h"
#include "gero.h"
#include "grab_action.h"
#include "guard.h"
#include "guard_defeat.h"
#include "guard_stance.h"
#include "hit_action.h"
#include "hook_hit.h"
#include "item_actions.h"
#include "item_use.h"
#include "knockback.h"
#include "kumihimo.h"
#include "ledge.h"
#include "linkage.h"
#include "player_frame.h"
#include "player_motion.h"
#include "scene_actor.h"
#include "skill_actions.h"
#include "stealth.h"
#include "three_hit.h"
#include "wall_cling.h"
#include "weapon_wave.h"

// Slots correspond to the action numbers passed to setActorAction.
// Each table has its own storage even when two sets of handlers agree.

// Slots 0 to 4
#define GUARD_STANCES \
    guardAlertStance, walkBackward, turnBackward, guardIdleStance, guardWalk

// Slots 5 to 10
#define GUARD_TURNS \
    directionalRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft, guardTurnRight

// Slots 5 to 10
#define PLAYER_MOVEMENT \
    movePlayerAction, standByAction, standByAction, crawlPassage, standByAction, standByAction

// Slots 11 to 15
#define GUARD_CROUCH \
    turnCrouchingBack, crouchForward, crouchBack, crouchLeft, crouchRight

// Slots 19 to 22
#define DIRECTIONAL_STEPS \
    directionalStepForward, directionalStepBack, directionalStepRight, directionalStepLeft

// Slots 23 to 29
#define ENEMY_FALL_AND_HITS \
    lethalHitAction, stealthDefeatAction, selectPickup, hangLedgeAction, dropLedgeAction, \
    enemyFallAction, guardHitAction

// Slots 23 to 29
#define PLAYER_FALL_AND_HITS \
    lethalHitAction, stealthDefeatAction, selectPickup, hangLedgeAction, dropLedgeAction, \
    playerFallAction, guardHitAction

// Slots 30 to 36
#define ENEMY_JUMPS \
    enemyStandingJump, enemyRunningJump, enemyBackJump, sideJump, sideJump, enemyDoubleJump, \
    enemyFlipJump

// Slots 30 to 36
#define PLAYER_JUMPS \
    standingJump, runningJump, backJump, sideJump, sideJump, doubleJump, flipJump

// Slots 38 to 47
#define STEALTH_PAIRS \
    rearStealth, rearStealthVictim, frontStealth, frontStealthVictim, leftStealth, \
    leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim

// Slots 48 to 53
#define NO_EXTRA_STEALTH \
    standByAction, standByAction, standByAction, standByAction, standByAction, standByAction

// Slots 61 to 67
#define PRONE_GRAPPLE_AND_WALL \
    proneStrike, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction, \
    wallJumpLeftAction, wallJumpRightAction

// Slots 68 to 74
#define DAMAGE_AND_CLASH \
    barrierHitAction, timedDamageAction, eatBaitAction, flinchAction, proneHitAction, \
    launchHitAction, bladeClashAction

// Slots 78 to 92
#define SHARED_REACTIONS_AND_ITEMS \
    useRevival, hookedActorAction, stageDefeatAction, wallImpactAction, guardBreakAction, \
    fireArrowHitAction, changeEquipmentAction, spinningHitAction, parryAction, deflectedAction, \
    droppedHitAction, trappedAction, dispatchItemAction, sourcedDamageAction, \
    timedBarrierHitAction

// Slots 93 to 104
#define NO_EXTRA_ACTIONS \
    standByAction, standByAction, standByAction, standByAction, standByAction, standByAction, \
    standByAction, standByAction, standByAction, standByAction, standByAction, standByAction

// Slots 93 to 104
#define DRAG_ACTIONS \
    standByAction, standByAction, standByAction, standByAction, standByAction, standByAction, \
    standByAction, dragBodyAction, draggedBodyAction, standByAction, standByAction, standByAction

// Slots 93 to 104
#define SELF_HIT_ACTIONS \
    standByAction, guardSelfHit, standByAction, standByAction, standByAction, standByAction, \
    standByAction, standByAction, standByAction, standByAction, standByAction, standByAction

// Actor type 23
DATA_SECTION ActorAction bs00Type23Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs00Rocks, bs00Thunder, bs00Warp, bs00IceFan,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs00Grab, bs00Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 42
DATA_SECTION ActorAction bs16Type42Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs16Quake,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, bs16GuardRush,
             bs16Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs16Grab, bs16Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 43
DATA_SECTION ActorAction bs17Type43Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs17Poison,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs17Capture, bs17CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, bs17Rush, slidingStrike, bs17Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs17Grab, bs17Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 24
DATA_SECTION ActorAction bs01Type24Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs01Rush,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs01Capture, bs01CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             standByAction, standByAction, standByAction, standByAction, bs01Throw, bs01Thrown,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, bs01DirectionalAttack, slidingStrike,
             bs01Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs01Grab, bs01Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 86
DATA_SECTION ActorAction bs01Type86Actions[ActorActionCount] = {
    /*  0 */ versusIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs01Combo,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ bs01Capture, bs01CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             standByAction, standByAction, standByAction, standByAction, bs01Throw, bs01Thrown,
    /* 54 */ airAttack, idleActor, idleActor, bs01Rush, selectBs01Attack58, selectEnemyAttack59,
             selectBs01Combo,
    /* 61 */ selectBs01Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs01Grab, bs01Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 25
DATA_SECTION ActorAction bs20Type25Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs02Special,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs02Capture, bs02CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs02GuardCombo, bs02HeavyAttack, slidingStrike,
             bs02GuardCombo,
    /* 61 */ standByAction, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs02Grab, bs02Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor types 26, 27
DATA_SECTION ActorAction bs02Type26Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs02Special,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs02Capture, bs02CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs02GuardCombo, bs02HeavyAttack, slidingStrike,
             bs02GuardCombo,
    /* 61 */ standByAction, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs02Throw, bs02Thrown,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 87
DATA_SECTION ActorAction bs02Type87Actions[ActorActionCount] = {
    /*  0 */ versusIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs02Special,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ bs02Capture, bs02CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             standByAction, standByAction, standByAction, standByAction, bs02Throw, bs02Thrown,
    /* 54 */ airAttack, standByAction, idleActor, bs02HeavyAttack, selectBs02Attack58,
             selectPlayerAttack59, selectBs02Combo,
    /* 61 */ selectBs02Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ barrierHitAction, timedDamageAction, playerEatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, bs02Grab, bs02Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 28
DATA_SECTION ActorAction bs03Type28Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs03Special,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs03Capture, bs03CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs03Attack57, bs03Attack58, bs03Attack59, bs03Strike,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs03Grab, bs03Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 88
DATA_SECTION ActorAction bs03Type88Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, bs03Special,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ bs03Capture, bs03CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs03Attack57, bs03Attack58, bs03Attack59, bs03Strike,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs03Grab, bs03Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 29
DATA_SECTION ActorAction bs04Type29Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs04Whirl,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs04Volley, bs04Volley, bs04Charge, bs04Strike,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs04Grab, bs04Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 89
DATA_SECTION ActorAction bs04Type89Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs04Attack,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs04Volley, bs04Whirl, bs04Charge, selectBs04Attack,
    /* 61 */ selectBs04Attack, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs04Grab, bs04Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 30
DATA_SECTION ActorAction bs05Type30Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs05Rush,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs05Capture, bs05CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, weaponWaveAction, bs05Strike,
             bs05GuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 41
DATA_SECTION ActorAction bs05Type41Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ turnCrouchingBack, pairedLeadAction, pairedHelperAction, pairedVictimAction,
             crouchRight, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, bs05AlternateAttack, bs05Strike,
             bs05GuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 90
DATA_SECTION ActorAction bs05Type90Actions[ActorActionCount] = {
    /*  0 */ versusIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs05Special,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ bs05Capture, bs05CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs05Rush, selectBs05Attack58, selectBs05Attack59,
             selectBs05Combo,
    /* 61 */ selectBs05Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 31
DATA_SECTION ActorAction bs06Type31Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk,
             GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs06DelayedShot,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, standByAction, bs06Attack58, bs06EnemyWarp,
             bs06Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 91
DATA_SECTION ActorAction bs06Type91Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs06Special,
    /* 19 */ bs06Warp, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ selectBs06AirAttack, idleActor, idleActor, bs06Counter, selectBs06Attack58,
             standByAction, selectBs06Combo,
    /* 61 */ selectBs06Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standByAction, standByAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor types 32, 44
DATA_SECTION ActorAction bs18Type32Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs18Volley,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs18WireThrow, bs18WireVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, bs18Special, bs18Special, slidingStrike,
             bs18SingleShot,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs18Grab, bs18Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 92
DATA_SECTION ActorAction bs18Type92Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs18Combo,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ bs18WireThrow, bs18WireVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs18Special, selectBs18Attack58, selectBs18Attack59,
             selectBs18Combo,
    /* 61 */ selectBs18Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, selectBs18Grab, selectBs18Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor types 33, 34
DATA_SECTION ActorAction bs08Type33Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs08ItemStance,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, standByAction, bs08DirectionalAttack, bs08Attack59,
             bs08GuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs08Grab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 93
DATA_SECTION ActorAction bs08Type93Actions[ActorActionCount] = {
    /*  0 */ versusIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs08Special,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, standByAction, idleActor, bs08Special, selectEnemyAttack58,
             selectBs08Attack59, selectBs08Combo,
    /* 61 */ selectBs08Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ barrierHitAction, timedDamageAction, playerEatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, bs08Grab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 35
DATA_SECTION ActorAction bs09Type35Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em02Type52Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, rikimaruGrabAction, rikimaruHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 36
DATA_SECTION ActorAction bs10Type36Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk, guardRun,
             guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft, guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, bs10Gatotu,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, guardForwardStrike,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 94
DATA_SECTION ActorAction bs10Type94Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectBs10Attack,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs10Gatotu, selectEnemyAttack58, selectBs10Attack59,
             selectBs10Attack,
    /* 61 */ selectBs10Attack, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 37
DATA_SECTION ActorAction bs11Type37Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs11DirectionalAttack,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs11Throw, bs11Thrown, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, bs11Attack58, bs11BloodAttack,
             bs11Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs11Grab, bs11Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 38
DATA_SECTION ActorAction bs12Type38Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em02Type52Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, rikimaruGrabAction, rikimaruHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 83
DATA_SECTION ActorAction pl20Type83Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             pl20DuelCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, pl20Grab, pl20Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 84
DATA_SECTION ActorAction pl01Type84Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             pl01DuelCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, ayameGrabAction, ayameHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 85
DATA_SECTION ActorAction pl02Type85Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             pl02DuelCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, tesshuGrabAction, tesshuHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor types 39, 40
DATA_SECTION ActorAction bs13Type39Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk, guardRun,
             guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft, guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs13Special, bs13Special, slidingStrike, bs13Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs13Grab, bs13Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 45
DATA_SECTION ActorAction bs19Type45Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk, guardRun,
             guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft, guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, bs19Attack58,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs19ArmCapture, bs19ArmVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs19Hadou, bs19Slide, slidingStrike, bs19Attack59,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs19Grab, bs19Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 96
DATA_SECTION ActorAction bs19Type96Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectRikimaruSpecial,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ bs19ArmCapture, bs19ArmVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, standByAction, idleActor, bs19Hadou, selectBs19Attack58,
             selectBs19Attack59, selectBs19Combo,
    /* 61 */ selectBs19Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ barrierHitAction, timedDamageAction, playerEatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, bs19Grab, bs19Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 106
DATA_SECTION ActorAction bs21Type106Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk,
             GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ bs21Capture, bs21CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs21Charge, bs21Attack58, bs21Attack59,
             bs21GuardCombo,
    /* 61 */ bs21GuardCombo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, selectBs21Grab, selectBs21Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 104
DATA_SECTION ActorAction bs21Type104Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectRikimaruSpecial,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ bs21Capture, bs21CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, bs21Charge, selectBs21Attack58, selectBs21Attack59,
             selectBs21Combo,
    /* 61 */ selectBs21Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, selectBs21Grab, selectBs21Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor type 107
DATA_SECTION ActorAction bs22Type107Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk,
             GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, standByAction, bs22Attack58, bs22Attack59,
             bs22GuardCombo,
    /* 61 */ bs22GuardCombo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, selectBs22Grab, selectBs22Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 105
DATA_SECTION ActorAction bs22Type105Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectRikimaruSpecial,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, standByAction, selectBs22Attack58,
             selectBs22Attack59, selectBs22Combo,
    /* 61 */ selectBs22Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, selectBs22Grab, selectBs22Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ DRAG_ACTIONS
};

// Actor types 46, 49
DATA_SECTION ActorAction em00Type46Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk, guardRun,
             guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft, guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, guardForwardStrike,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor types 47, 50, 109
DATA_SECTION ActorAction em00Type47Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft,
             guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             guardBow,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor types 48, 51, 110
DATA_SECTION ActorAction em00Type48Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft,
             guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em11Melee,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 52
DATA_SECTION ActorAction em02Type52Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em02Type52Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor type 53
DATA_SECTION ActorAction em02Type53Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, em02Special,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em02Type53Combo,
    /* 61 */ proneStrike, pullToGrapple, wallClingAction, guardWallJump, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor type 54
DATA_SECTION ActorAction em03Type54Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em03Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardItemDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor type 55
DATA_SECTION ActorAction em04Type55Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ em04Capture, em04CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, em04Rush, slidingStrike,
             em04Type98Combo,
    /* 61 */ em04Type98Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor type 56
DATA_SECTION ActorAction em04Type56Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, em04Special,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, em04BlastRush, slidingStrike,
             em04Type99Combo,
    /* 61 */ em04Type99Combo, pullToGrapple, wallClingAction, guardWallJump, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor type 98
DATA_SECTION ActorAction em04Type98Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectRikimaruSpecial,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ em04Capture, em04CaptureVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em04Rush, selectEnemyAttack58, selectEnemyAttack59,
             selectEm04Type98Combo,
    /* 61 */ selectEm04Type98Combo, pullToGrapple, wallClingAction, wallJumpAction,
             wallJumpBackAction, wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, dragBodyAction, draggedBodyAction, standByAction,
             standByAction, standByAction
};

// Actor type 99
DATA_SECTION ActorAction em04Type99Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectEm04Special,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, ENEMY_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em04BlastRush, selectEnemyAttack58,
             selectEnemyAttack59, selectEm04Type99Combo,
    /* 61 */ selectEm04Type99Combo, pullToGrapple, wallClingAction, wallJumpAction,
             wallJumpBackAction, wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, dragBodyAction, draggedBodyAction, standByAction,
             standByAction, standByAction
};

// Actor types 57, 59
DATA_SECTION ActorAction em05Type57Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, em05Slide,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, em05Grab, em05Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 58
DATA_SECTION ActorAction em05Type58Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, em05Slide, guardBow,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, em05Grab, em05Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor types 60, 76, 77, 78
DATA_SECTION ActorAction em06Type60Actions[ActorActionCount] = {
    /*  0 */ em06AlertStance, em06Back, turnBackward, em06PatrolStance, em06Walk, em06Run,
             guardTurnLeft, guardTurnRight, crawlPassage, em06TurnLeft, em06TurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, geroAction,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction,
    /* 38 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             NO_EXTRA_STEALTH,
    /* 54 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, em06Attack,
    /* 61 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, idleActor, idleActor,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 61
DATA_SECTION ActorAction em07Type61Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, fireBreathAction,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em07Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 72
DATA_SECTION ActorAction em17Type72Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, fireBreathAction,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em07Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 62
DATA_SECTION ActorAction em08Type62Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, em08Whirl,
    /* 19 */ DIRECTIONAL_STEPS, lethalHitAction, stealthDefeatAction, em08Pickup, hangLedgeAction,
             dropLedgeAction, enemyFallAction, guardHitAction,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em08Throw, em08Volley, em08Slide, em08Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, em08Grab, em08Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor type 100
DATA_SECTION ActorAction em08Type100Actions[ActorActionCount] = {
    /*  0 */ em08Idle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, em08Idle,
             crouchFlip, em08Whirl,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, lethalHitAction,
             stealthDefeatAction, em08Pickup, hangLedgeAction, dropLedgeAction, playerFallAction,
             guardHitAction,
    /* 30 */ em08Flight, runningJump, backJump, sideJump, sideJump, doubleJump, flipJump,
             wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em08Throw, em08Whirl, em08Slide, selectEm08Attack,
    /* 61 */ selectEm08Attack, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, em08Grab, em08Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, dragBodyAction, draggedBodyAction, standByAction,
             standByAction, standByAction
};

// Actor type 63
DATA_SECTION ActorAction em09Type63Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, em09Cast,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ rearStealth, em09Captured, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, airStealth, airStealthVictim,
             NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em09Capture, em09Capture, slidingStrike, em09Trail,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, rikimaruGrabAction, rikimaruHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 64
DATA_SECTION ActorAction em10Type64Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, em10Rush,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em10Hadou, em10Hadou, em10Slide, em10Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs13Grab, bs13Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 65
DATA_SECTION ActorAction em11Type65Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft,
             guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em11Melee,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 66
DATA_SECTION ActorAction em11Type66Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, em11Strike,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em11SingleShot, em11SingleShot, slidingStrike,
             em11Volley,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardBlastDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor types 10, 67, 69
DATA_SECTION ActorAction npc07Type10Actions[ActorActionCount] = {
    /*  0 */ em12AlertStance, walkBackward, turnBackward, em12PatrolStance, em12Walk, em12Run,
             guardTurnLeft, guardTurnRight, crawlPassage, em12TurnLeft, em12TurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em12Leap,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ barrierHitAction, timedDamageAction, em12EatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, em12Grab, em12Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 68
DATA_SECTION ActorAction em13Type68Actions[ActorActionCount] = {
    /*  0 */ em12AlertStance, walkBackward, turnBackward, em12PatrolStance, em12Walk, em12Run,
             guardTurnLeft, guardTurnRight, crawlPassage, em12TurnLeft, em12TurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em12Type68Leap,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ barrierHitAction, timedDamageAction, em12EatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, em12Type68Grab, em12Type68Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 70
DATA_SECTION ActorAction em15Type70Actions[ActorActionCount] = {
    /*  0 */ em12AlertStance, walkBackward, standByAction, em12PatrolStance, em12Walk, em12Run,
             guardTurnLeft, guardTurnRight, crawlPassage, em12TurnLeft, em12TurnRight,
    /* 11 */ turnCrouchingBack, pairedLeadAction, pairedHelperAction, pairedVictimAction,
             crouchRight, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ directionalStepForward, directionalStepBack, em15LeftLunge, em15RightLunge,
             ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em15BackLunge, em15BackLunge, em15Lunge, em15Charge,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ barrierHitAction, timedDamageAction, em12EatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, flinchAction, em15Grab, em15Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 71
DATA_SECTION ActorAction em28Type71Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em28Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardItemDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, standByAction, standByAction, standByAction,
             standByAction, standByAction
};

// Actor type 101
DATA_SECTION ActorAction em28Type101Actions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectRikimaruSpecial,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, selectEnemyAttack58,
             selectEnemyAttack59, selectEm28Combo,
    /* 61 */ selectEm28Combo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardItemDefeat, standByAction, standByAction, standByAction,
             standByAction, standByAction, dragBodyAction, draggedBodyAction, standByAction,
             standByAction, standByAction
};

// Actor type 73
DATA_SECTION ActorAction em18Type73Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 74
DATA_SECTION ActorAction em18Type74Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             guardBow,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 75
DATA_SECTION ActorAction em18Type75Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, crawlPassage, guardTurnLeft,
             guardTurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             em11Melee,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 79
DATA_SECTION ActorAction em22Type79Actions[ActorActionCount] = {
    /*  0 */ em12AlertStance, walkBackward, turnBackward, em12PatrolStance, em12Walk, em12Run,
             guardTurnLeft, guardTurnRight, crawlPassage, em12TurnLeft, em12TurnRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, em22DoubleStrike,
             em22Strike,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ barrierHitAction, timedDamageAction, em12EatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, flinchAction, em22Grab, em22Held,
    /* 78 */ useRevival, flinchAction, stageDefeatAction, wallImpactAction, guardBreakAction,
             fireArrowHitAction, changeEquipmentAction, spinningHitAction, parryAction,
             deflectedAction, droppedHitAction, trappedAction, dispatchItemAction,
             sourcedDamageAction, timedBarrierHitAction,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 80
DATA_SECTION ActorAction em23Type80Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, GUARD_TURNS,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, em23Attack58,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, em10Slide,
             em23GuardCombo,
    /* 61 */ em23GuardCombo, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs13Grab, bs13Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 102
DATA_SECTION ActorAction em23Type102Actions[ActorActionCount] = {
    /*  0 */ versusIdle, heldBlock, standByAction, standByAction, standByAction, PLAYER_MOVEMENT,
    /* 11 */ standByAction, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectEm23Special,
    /* 19 */ evadeAction, standByAction, feignDeath, standByAction, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, em23Hadou, selectEm23Attack58, selectEm23Attack59,
             selectEm23Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs13Grab, bs13Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ standByAction, guardSelfHit, standByAction, standByAction, standByAction,
             standByAction, standByAction, dragBodyAction, draggedBodyAction, standByAction,
             standByAction, standByAction
};

// Actor type 81
DATA_SECTION ActorAction em24Type81Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk, guardRun,
             guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft, guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, guardForwardStrike,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 82
DATA_SECTION ActorAction em25Type82Actions[ActorActionCount] = {
    /*  0 */ GUARD_STANCES, guardRun, guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft,
             guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, em25Burst,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, em25Strike, slidingStrike,
             em25SingleShot,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor type 108
DATA_SECTION ActorAction em29Type108Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk, guardRun,
             guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft, guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, guardForwardStrike,
             em29Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, standardEnemyGrab, standardEnemyHeld,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 111
DATA_SECTION ActorAction em30Type111Actions[ActorActionCount] = {
    /*  0 */ guardAlertStance, walkBackward, standByAction, guardIdleStance, guardWalk, guardRun,
             guardTurnLeft, guardTurnRight, standByAction, guardTurnLeft, guardTurnRight,
    /* 11 */ standByAction, standByAction, standByAction, standByAction, standByAction,
             enemyCrouchIdle, standByAction, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ standByAction, idleActor, idleActor, enemyAttack57, enemyAttack58, guardForwardStrike,
             em30Combo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, bs13Grab, bs13Held,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ SELF_HIT_ACTIONS
};

// Actor type 3
DATA_SECTION ActorAction npc00Type3Actions[ActorActionCount] = {
    /*  0 */ alarmedNpc00, walkBackward, turnBackward, idleNpc00, walkNpc00, runNpc00,
             guardTurnLeft, guardTurnRight, crawlPassage, turnNpc00Left, turnNpc00Right,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, rikimaruGrabAction, rikimaruHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor types 4, 5, 6, 7, 8, 11, 17, 18, 19, 20, 21, 22, 112
DATA_SECTION ActorAction npc01Type4Actions[ActorActionCount] = {
    /*  0 */ alarmedCivilian, walkBackward, turnBackward, idleCivilian, walkCivilian, runCivilian,
             guardTurnLeft, guardTurnRight, crawlPassage, turnCivilianLeft, turnCivilianRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, rikimaruGrabAction, rikimaruHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor types 9, 12, 13, 14, 15, 16
DATA_SECTION ActorAction npc06Type9Actions[ActorActionCount] = {
    /*  0 */ alarmedCivilian, walkBackward, turnBackward, idleCivilian, walkCivilian, runCivilian,
             guardTurnLeft, guardTurnRight, crawlPassage, turnCivilianLeft, turnCivilianRight,
    /* 11 */ GUARD_CROUCH, enemyCrouchIdle, crouchFlip, playerSpecial,
    /* 19 */ DIRECTIONAL_STEPS, ENEMY_FALL_AND_HITS,
    /* 30 */ ENEMY_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, NO_EXTRA_STEALTH,
    /* 54 */ airAttack, idleActor, idleActor, enemyAttack57, enemyAttack58, slidingStrike,
             basicGuardCombo,
    /* 61 */ PRONE_GRAPPLE_AND_WALL,
    /* 68 */ DAMAGE_AND_CLASH, knockbackAction, rikimaruGrabAction, rikimaruHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ NO_EXTRA_ACTIONS
};

// Actor types 0, 97, 103
DATA_SECTION ActorAction rikimaruActions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, jointAttacker<9, playActorAnimation>,
             jointAttacker<10, playSharedAnimation>, jointVictim<11>, movePlayerAction,
             standByAction, standByAction, crawlPassage, jointAttacker<12, playActorAnimation>,
             jointAttacker<13, playSharedAnimation>,
    /* 11 */ jointVictim<14>, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectRikimaruSpecial,
    /* 19 */ evadeAction, wallKickAction, feignDeath, ceilingCling, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ STEALTH_PAIRS, acrossStepStealth, acrossStepVictim, standByAction, standByAction,
             wrathCharge, wrathVictim,
    /* 54 */ airAttack, standByAction, rikimaruMindControl, wrathPrayer, selectPlayerAttack58,
             selectPlayerAttack59, selectRikimaruCombo,
    /* 61 */ selectProneStrike, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ barrierHitAction, timedDamageAction, playerEatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, rikimaruGrabAction,
             rikimaruHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ runIntoLeap, jointAttacker<20, playActorAnimation>,
             jointAttacker<21, playSharedAnimation>, jointVictim<22>,
             jointAttacker<110, playActorAnimation>, jointAttacker<111, playSharedAnimation>,
             jointVictim<112>, dragBodyAction, draggedBodyAction, standByAction, ukemiAction,
             ukemiRollAction
};

// Actor types 1, 95
DATA_SECTION ActorAction ayameActions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, jointAttacker<9, playActorAnimation>,
             jointAttacker<10, playSharedAnimation>, jointVictim<11>, movePlayerAction,
             standByAction, standByAction, crawlPassage, jointAttacker<12, playActorAnimation>,
             jointAttacker<13, playSharedAnimation>,
    /* 11 */ jointVictim<14>, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectAyameSpecial,
    /* 19 */ evadeAction, wallKickAction, feignDeath, ceilingCling, PLAYER_FALL_AND_HITS,
    /* 30 */ PLAYER_JUMPS, wallRebound,
    /* 38 */ rearStealth, rearStealthVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, ayameAirStealth,
             airStealthVictim, acrossStepStealth, acrossStepVictim, standByAction, standByAction,
             standByAction, ayameWrathVictim,
    /* 54 */ airAttack, standByAction, ayameMindControl, ayameWrath, selectPlayerAttack58,
             selectPlayerAttack59, selectAyameCombo,
    /* 61 */ selectProneStrike, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ barrierHitAction, timedDamageAction, playerEatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, ayameGrabAction, ayameHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ runIntoLeap, jointAttacker<20, playActorAnimation>,
             jointAttacker<21, playSharedAnimation>, jointVictim<22>,
             jointAttacker<110, playActorAnimation>, jointAttacker<111, playSharedAnimation>,
             jointVictim<112>, dragBodyAction, draggedBodyAction, standByAction, ukemiAction,
             ukemiRollAction
};

// Actor type 2
DATA_SECTION ActorAction tesshuActions[ActorActionCount] = {
    /*  0 */ playerIdle, heldBlock, jointAttacker<9, playActorAnimation>,
             jointAttacker<10, playSharedAnimation>, jointVictim<11>, movePlayerAction,
             standByAction, standByAction, crawlPassage, jointAttacker<12, playActorAnimation>,
             jointAttacker<13, playSharedAnimation>,
    /* 11 */ jointVictim<14>, crouchWalk, standByAction, standByAction, standByAction, crouchIdle,
             crouchFlip, selectTesshuSpecial,
    /* 19 */ evadeAction, wallKickAction, feignDeath, ceilingCling, PLAYER_FALL_AND_HITS,
    /* 30 */ standingJump, runningJump, backJump, cordAttack, caughtByCord, doubleJump, flipJump,
             wallRebound,
    /* 38 */ rearStealth, rearStealthVictim, frontStealth, frontStealthVictim, leftStealth,
             leftStealthVictim, rightStealth, rightStealthVictim, tesshuAirStealth,
             airStealthVictim, acrossStepStealth, acrossStepVictim, standByAction, standByAction,
             standByAction, standByAction,
    /* 54 */ airAttack, tesshuAnimalCall, enrageAction, tesshuChargeAction, tesshuAttack58,
             tesshuAttack59, selectTesshuCombo,
    /* 61 */ selectProneStrike, pullToGrapple, wallClingAction, wallJumpAction, wallJumpBackAction,
             wallJumpLeftAction, wallJumpRightAction,
    /* 68 */ barrierHitAction, timedDamageAction, playerEatBait, flinchAction, proneHitAction,
             launchHitAction, bladeClashAction, knockbackAction, tesshuGrabAction,
             tesshuHeldAction,
    /* 78 */ SHARED_REACTIONS_AND_ITEMS,
    /* 93 */ runIntoLeap, jointAttacker<20, playActorAnimation>,
             jointAttacker<21, playSharedAnimation>, jointVictim<22>,
             jointAttacker<110, playActorAnimation>, jointAttacker<111, playSharedAnimation>,
             jointVictim<112>, dragBodyAction, draggedBodyAction, standByAction, ukemiAction,
             ukemiRollAction
};
