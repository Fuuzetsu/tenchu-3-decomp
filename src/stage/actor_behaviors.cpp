#include "actor_dispatch.h"
#include "attack_selection.h"
#include "bs01_actions.h"
#include "bs02_actions.h"
#include "bs03_actions.h"
#include "bs13_actions.h"
#include "bs21_actions.h"
#include "charm_shots.h"
#include "civilian.h"
#include "duel.h"
#include "enemy.h"
#include "enemy_behavior.h"
#include "enemy_combo.h"
#include "linkage.h"
#include "scene_actor.h"

// Indexed by setActorBehavior. An idle slot still has a callable handler.

// Actor type 23
DATA_SECTION ActorAction bs00Type23Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor type 42
DATA_SECTION ActorAction bs16Type42Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseThreeHitChain,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor type 43
DATA_SECTION ActorAction bs17Type43Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseThreeHitChain,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor types 24, 86
DATA_SECTION ActorAction bs01Type24Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseBs01Chain,
    idleActor, idleActor, readBs01Guard, idleActor, chooseEnemyClashInput
};

// Actor types 25, 26, 27, 87
DATA_SECTION ActorAction bs20Type25Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseBs02Chain,
    idleActor, idleActor, readBs02Guard, idleActor, chooseEnemyClashInput
};

// Duplicate of the BS20 handler list with no directory reference.
DATA_SECTION ActorAction bs02UnusedBehaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseBs02Chain,
    idleActor, idleActor, readBs02Guard, idleActor, chooseEnemyClashInput
};

// Actor types 28, 88
DATA_SECTION ActorAction bs03Type28Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, readBs03Guard, idleActor, chooseEnemyClashInput
};

// Actor types 29, 89
DATA_SECTION ActorAction bs04Type29Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, readBs02Guard, idleActor, chooseEnemyClashInput
};

// Actor types 30, 90
DATA_SECTION ActorAction bs05Type30Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseBs06Chain,
    idleActor, idleActor, readBs01Guard, idleActor, chooseEnemyClashInput
};

// Actor type 41
DATA_SECTION ActorAction bs05Type41Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseBs06Chain,
    idleActor, idleActor, readBs01Guard, idleActor, chooseEnemyClashInput
};

// Actor types 31, 91
DATA_SECTION ActorAction bs06Type31Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseBs06Chain,
    idleActor, idleActor, readBs06Guard, idleActor, chooseEnemyClashInput
};

// Actor types 32, 44, 92
DATA_SECTION ActorAction bs18Type32Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, readBs18Guard, idleActor, chooseEnemyClashInput
};

// Actor types 33, 34, 93
DATA_SECTION ActorAction bs08Type33Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs08Swings,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor type 35
DATA_SECTION ActorAction bs09Type35Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor types 36, 94
DATA_SECTION ActorAction bs10Type36Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs10Swings,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor type 37
DATA_SECTION ActorAction bs11Type37Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, clearBs11Input, idleActor, chooseEnemyClashInput
};

// Actor type 38
DATA_SECTION ActorAction bs12Type38Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readDuelFollowup, idleActor, advanceEnemy, idleActor,
    idleActor, idleActor, readBs19Guard, idleActor, chooseEnemyClashInput
};

// Actor type 83
DATA_SECTION ActorAction pl20Type83Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readDuelFollowup, idleActor, advanceEnemy, choosePl20Chain,
    idleActor, idleActor, readBs19Guard, idleActor, chooseEnemyClashInput
};

// Actor type 84
DATA_SECTION ActorAction pl01Type84Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readDuelFollowup, idleActor, advanceEnemy, choosePl01Chain,
    idleActor, idleActor, readBs19Guard, idleActor, chooseEnemyClashInput
};

// Actor type 85
DATA_SECTION ActorAction pl02Type85Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readDuelFollowup, idleActor, advanceEnemy, chooseThreeHitChain,
    idleActor, idleActor, readBs19Guard, idleActor, chooseEnemyClashInput
};

// Actor types 39, 40
DATA_SECTION ActorAction bs13Type39Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor types 45, 96
DATA_SECTION ActorAction bs19Type45Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, readBs19Guard, idleActor, chooseEnemyClashInput
};

// Actor types 104, 106
DATA_SECTION ActorAction bs21Type104Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseBs21Chain,
    idleActor, idleActor, readBs02Guard, idleActor, chooseEnemyClashInput
};

// Actor types 105, 107
DATA_SECTION ActorAction bs22Type105Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseBs22Chain,
    idleActor, idleActor, readBs02Guard, idleActor, chooseEnemyClashInput
};

// Actor types 46, 49
DATA_SECTION ActorAction em00Type46Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs10Swings,
    idleActor, idleActor, chooseEm00Block, idleActor, chooseEnemyClashInput
};

// Actor types 47, 50
DATA_SECTION ActorAction em00Type47Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs10Swings,
    idleActor, idleActor, chooseEm00Block, idleActor, chooseEnemyClashInput
};

// Actor types 48, 51
DATA_SECTION ActorAction em00Type48Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs10Swings,
    idleActor, idleActor, chooseEm00Block, idleActor, chooseEnemyClashInput
};

// Actor type 52
DATA_SECTION ActorAction em02Type52Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm02Type52Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor type 53
DATA_SECTION ActorAction em02Type53Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm02Type53Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor type 54
DATA_SECTION ActorAction em03Type54Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm03Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor types 55, 98
DATA_SECTION ActorAction em04Type55Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm04Type98Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor types 56, 99
DATA_SECTION ActorAction em04Type56Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm04Type99Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor types 57, 59
DATA_SECTION ActorAction em05Type57Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs08Swings,
    idleActor, idleActor, chooseEm05Block, idleActor, chooseEnemyClashInput
};

// Actor type 58
DATA_SECTION ActorAction em05Type58Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs08Swings,
    idleActor, idleActor, chooseEm05Block, idleActor, chooseEnemyClashInput
};

// Actor types 60, 76, 77, 78
DATA_SECTION ActorAction em06Type60Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor type 61
DATA_SECTION ActorAction em07Type61Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseEm07Combo,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor type 72
DATA_SECTION ActorAction em17Type72Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseEm07Combo,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor types 62, 100
DATA_SECTION ActorAction em08Type62Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readEm08Swings,
    idleActor, idleActor, idleActor, idleActor, chooseEnemyClashInput
};

// Actor type 63
DATA_SECTION ActorAction em09Type63Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor type 64
DATA_SECTION ActorAction em10Type64Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseEm10Combo,
    idleActor, idleActor, chooseEm10Block, idleActor, chooseEnemyClashInput
};

// Actor type 65
DATA_SECTION ActorAction em11Type65Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, chooseEm11Block, idleActor, chooseEnemyClashInput
};

// Actor type 66
DATA_SECTION ActorAction em11Type66Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, chooseEm11Block, idleActor, chooseEnemyClashInput
};

// Actor types 10, 67, 69
DATA_SECTION ActorAction npc07Type10Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, backAwayCivilian, holdEnemy,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor type 68
DATA_SECTION ActorAction em13Type68Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, backAwayCivilian, holdEnemy,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor type 70
DATA_SECTION ActorAction em15Type70Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor types 71, 101
DATA_SECTION ActorAction em28Type71Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseEm28Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor type 73
DATA_SECTION ActorAction em18Type73Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs08Swings,
    idleActor, idleActor, chooseEm18Block, idleActor, chooseEnemyClashInput
};

// Actor type 74
DATA_SECTION ActorAction em18Type74Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs08Swings,
    idleActor, idleActor, chooseEm18Block, idleActor, chooseEnemyClashInput
};

// Actor type 75
DATA_SECTION ActorAction em18Type75Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs08Swings,
    idleActor, idleActor, chooseEm18Block, idleActor, chooseEnemyClashInput
};

// Actor type 79
DATA_SECTION ActorAction em22Type79Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, backAwayCivilian, holdEnemy,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor types 80, 102
DATA_SECTION ActorAction em23Type80Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseEm23Combo,
    idleActor, idleActor, chooseEm23Block, idleActor, chooseEnemyClashInput
};

// Actor type 81
DATA_SECTION ActorAction em24Type81Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs10Swings,
    idleActor, idleActor, chooseEm23Block, idleActor, chooseEnemyClashInput
};

// Actor type 82
DATA_SECTION ActorAction em25Type82Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, clearBs11Input, idleActor, chooseEnemyClashInput
};

// Actor type 108
DATA_SECTION ActorAction em29Type108Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseEm29Combo,
    idleActor, idleActor, chooseEm00Block, idleActor, chooseEnemyClashInput
};

// Actor type 109
DATA_SECTION ActorAction em29Type109Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs10Swings,
    idleActor, idleActor, chooseEm00Block, idleActor, chooseEnemyClashInput
};

// Actor type 110
DATA_SECTION ActorAction em29Type110Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, readBs10Swings,
    idleActor, idleActor, chooseEm00Block, idleActor, chooseEnemyClashInput
};

// Actor type 111
DATA_SECTION ActorAction em30Type111Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, chooseEm29Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor type 3
DATA_SECTION ActorAction npc00Type3Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, backAwayCivilian, stopCivilian,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor types 4, 5, 6, 7, 8, 11, 17, 18, 19, 20, 21, 22, 112
DATA_SECTION ActorAction npc01Type4Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, backAwayCivilian, stopCivilian,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor types 9, 12, 13, 14, 15, 16
DATA_SECTION ActorAction npc06Type9Behaviors[ActorBehaviorCount] = {
    updateEnemyInput, idleActor, idleActor, advanceEnemy, holdEnemy,
    idleActor, idleActor, holdEnemy, idleActor, chooseEnemyClashInput
};

// Actor types 0, 97, 103
DATA_SECTION ActorAction rikimaruBehaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm02Type52Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor types 1, 95
DATA_SECTION ActorAction ayameBehaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm02Type52Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};

// Actor type 2
DATA_SECTION ActorAction tesshuBehaviors[ActorBehaviorCount] = {
    updateEnemyInput, readBs01Followup, idleActor, advanceEnemy, chooseEm02Type52Combo,
    idleActor, idleActor, chooseEm02Block, idleActor, chooseEnemyClashInput
};
