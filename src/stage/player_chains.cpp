#include "attack_selection.h"
#include "character.h"
#include "enemy.h"
#include "linkage.h"
#include "player_frame.h"
#include "settings.h"

// The input reader selects the next window by phase. Two finishers
// can have identical frame bounds but different animation and damage.
DATA_SECTION AttackWindow rikimaruWindows[] = {
    {19, 29, 2}, {26, 36, 2}, {38, 48, 2}, {32, 44, 2}, {30, 34, 2}, {30, 34, 2}
};
DATA_SECTION AttackWindow alternateWindows[] = {{33, 60, 2}, {10, 27, 2}, {24, 46, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow weapon5Windows[] = {{35, 40, 2}, {30, 35, 2}, {255, 0, 2}};
DATA_SECTION AttackWindow ayameWindows[] = {
    {18, 28, 2}, {13, 25, 2}, {18, 28, 2}, {34, 40, 0}, {24, 30, 2}, {255, 0, 0}, {255, 0, 2}
};
DATA_SECTION AttackWindow tesshuWindows[] = {{20, 35, 2}, {22, 30, 2}, {255, 0, 2}};

DATA_SECTION ActorFrameEvent rikimaruReverse[] = {
    {16, FrameVisibility, 1, 1}, {18, FrameRandomSound, 1, 0}, {19, FrameEffect, 1, 3},
    {19, FrameFootstep, 2, 0}, {23, FrameDamage, 7, 7},
    {23, FrameBeginAttack, 0x100000, 0x10000}, {26, FrameVoice, 15, 0},
    {29, FrameEndAttack, 0, 0}, {29, FrameVisibility, 1, 0}, {29, FrameEndAttack, 0, 0},
    {31, FrameShake, 1, 0}, {54, FrameEffect, 1, 3}, {59, FrameFootstep, 2, 0},
    {63, FrameEffect, 1, 2}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruFirst[] = {
    {10, FrameVoice, 15, 0}, {10, FrameRandomSound, 1, 0}, {11, FrameEffect, 1, 3},
    {11, FrameFootstep, 2, 0}, {13, FrameDamage, 7, 7},
    {13, FrameBeginAttack, 0x100000, 0x10000}, {13, FrameVisibility, 1, 1},
    {13, FrameEffect, 1, 2}, {16, FrameEndAttack, 0, 0}, {17, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruSecond[] = {
    {10, FrameRandomSound, 2, 1}, {16, FrameVoice, 16, 0}, {16, FrameVisibility, 1, 1},
    {18, FrameDamage, 10, 10}, {18, FrameBeginAttack, 0x100000, 0x10000},
    {18, FrameEffect, 1, 3}, {18, FrameFootstep, 2, 0}, {19, FrameEffect, 1, 2},
    {21, FrameEndAttack, 0, 0}, {22, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruThird[] = {
    {23, FrameVisibility, 1, 1}, {28, FrameEffect, 1, 3}, {28, FrameFootstep, 2, 0},
    {29, FrameDamage, 10, 10}, {29, FrameBeginAttack, 1, 0x10000}, {30, FrameVoice, 17, 0},
    {30, FrameEffect, 1, 2}, {30, FrameRandomSound, 2, 0}, {32, FrameEndAttack, 0, 0},
    {32, FrameShake, 1, 0}, {38, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruAltFinish[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0}, {10, FrameEffect, 1, 3},
    {12, FrameEffect, 1, 3}, {14, FrameDamage, 10, 10},
    {14, FrameBeginAttack, 0x1a11009, 0x40000}, {15, FrameEffect, 1, 3},
    {19, FrameFootstep, 2, 0}, {21, FrameSound, 63, 0}, {21, FrameVoice, 17, 0},
    {22, FrameEffect, 1, 3}, {24, FrameEndAttack, 0, 0}, {30, FrameShake, 1, 0},
    {31, FrameEffect, 1, 3}, {50, FrameCamera, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruFinish[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0}, {10, FrameEffect, 1, 3},
    {12, FrameEffect, 1, 3}, {14, FrameDamage, 10, 10},
    {14, FrameBeginAttack, 0x1a10009, 0x40000}, {15, FrameEffect, 1, 3},
    {19, FrameFootstep, 2, 0}, {21, FrameSound, 63, 0}, {21, FrameVoice, 17, 0},
    {22, FrameEffect, 1, 3}, {24, FrameEndAttack, 0, 0}, {30, FrameShake, 1, 0},
    {31, FrameEffect, 1, 3}, {50, FrameCamera, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruAltLunge[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 2, 0}, {19, FrameEffect, 1, 3},
    {20, FrameDamage, 10, 10}, {20, FrameBeginAttack, 0xa11009, 0x40000},
    {23, FrameEffect, 1, 3}, {24, FrameEndAttack, 0, 0}, {26, FrameEffect, 1, 3},
    {28, FrameFootstep, 2, 0}, {30, FrameSound, 63, 0}, {30, FrameVoice, 17, 0},
    {31, FrameEffect, 1, 3}, {40, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruLunge[] = {
    {14, FrameEffect, 1, 2}, {14, FrameFootstep, 2, 0}, {19, FrameEffect, 1, 3},
    {20, FrameDamage, 10, 10}, {20, FrameBeginAttack, 0xa10008, 0x40000},
    {23, FrameEffect, 1, 3}, {24, FrameEndAttack, 0, 0}, {26, FrameEffect, 1, 3},
    {28, FrameFootstep, 2, 0}, {30, FrameSound, 63, 0}, {30, FrameVoice, 17, 0},
    {31, FrameEffect, 1, 3}, {40, FrameEffect, 1, 3}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruOpening[] = {
    {9, FrameEffect, 2, 2}, {13, FrameEffect, 2, 3}, {21, FrameEffect, 2, 2},
    {26, FrameDamage, 20, 20}, {26, FrameBeginAttack, 0x1a20010, 0x30000},
    {26, FrameSound, 16, 0}, {27, FrameEffect, 2, 2}, {29, FrameShake, 1, 0},
    {30, FrameVoice, 17, 0}, {30, FrameVibrate, 100, 30}, {33, FrameEndAttack, 0, 0},
    {34, FrameEffect, 2, 2}, {35, FrameEffect, 2, 3}, {38, FrameFootstep, 2, 0},
    {70, FrameCamera, 0, 0}, {88, FrameEffect, 2, 2}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent weapon5First[] = {
    {22, FrameEffect, 2, 3}, {23, FrameEffect, 2, 2}, {23, FrameFootstep, 2, 0},
    {25, FrameVisibility, 1, 1}, {25, FrameDamage, 12, 30},
    {25, FrameBeginAttack, 0x100000, 0x10000}, {26, FrameVoice, 15, 0},
    {28, FrameRandomSound, 5, 0}, {32, FrameEndAttack, 0, 0}, {32, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent weapon5Second[] = {
    {16, FrameEffect, 2, 2}, {18, FrameEffect, 2, 3}, {19, FrameFootstep, 2, 0},
    {20, FrameVisibility, 1, 1}, {22, FrameDamage, 14, 30},
    {22, FrameBeginAttack, 0x100000, 0x10000}, {23, FrameVoice, 16, 0},
    {25, FrameRandomSound, 5, 0}, {27, FrameEndAttack, 0, 0}, {30, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent weapon5Third[] = {
    {19, FrameEffect, 2, 2}, {20, FrameFootstep, 2, 0}, {23, FrameEffect, 2, 3},
    {26, FrameVisibility, 1, 1}, {27, FrameDamage, 20, 50},
    {27, FrameBeginAttack, 0x1040, 0x10000}, {28, FrameVoice, 17, 0},
    {30, FrameRandomSound, 5, 0}, {33, FrameEndAttack, 0, 0}, {39, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent alternateFirst[] = {
    {2, FrameVisibility, 1, 1}, {10, FrameRandomSound, 4, 0}, {24, FrameDamage, 7, 7},
    {24, FrameBeginAttack, 9, 0x10000}, {35, FrameEndAttack, 0, 0}, {35, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent alternateSecond[] = {
    {2, FrameVisibility, 1, 1}, {29, FrameRandomSound, 4, 0}, {29, FrameDamage, 7, 7},
    {29, FrameBeginAttack, 1, 0x10000}, {39, FrameVisibility, 1, 0}, {39, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameFirst[] = {
    {2, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0},
    {7, FrameEffect, 1, 3}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 5, 5},
    {12, FrameBeginAttack, 0x100000, 0x90000}, {15, FrameVoice, 15, 0},
    {16, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameSecond[] = {
    {2, FrameVisibility, 1, 1}, {4, FrameDamage, 5, 5},
    {4, FrameBeginAttack, 0x100000, 0x10000}, {5, FrameEffect, 1, 2},
    {8, FrameRandomSound, 1, 0}, {11, FrameEndAttack, 0, 0}, {15, FrameVoice, 16, 0},
    {22, FrameEffect, 1, 3}, {22, FrameFootstep, 2, 0}, {36, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameEarlyFinish[] = {
    {21, FrameVisibility, 1, 1}, {21, FrameDamage, 10, 10}, {21, FrameBeginAttack, 1, 0x10000},
    {22, FrameEffect, 1, 3}, {23, FrameVoice, 17, 0}, {25, FrameEndAttack, 0, 0},
    {25, FrameEffect, 1, 2}, {28, FrameVisibility, 1, 0}, {34, FrameSound, 24, 0},
    {47, FrameEffect, 4, 1}, {70, FrameEffect, 4, 1}, {70, FrameFootstep, 6, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameThird[] = {
    {10, FrameVisibility, 1, 1}, {11, FrameDamage, 5, 5},
    {11, FrameBeginAttack, 0x100001, 0x10000}, {13, FrameRandomSound, 1, 0},
    {15, FrameEndAttack, 0, 0}, {20, FrameEffect, 1, 3}, {20, FrameFootstep, 2, 0},
    {21, FrameVoice, 15, 0}, {23, FrameEffect, 1, 2}, {36, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameLateFinish[] = {
    {7, FrameRandomSound, 1, 1}, {7, FrameVisibility, 1, 1}, {8, FrameDamage, 5, 5},
    {8, FrameBeginAttack, 0x100000, 0x10000}, {12, FrameEndAttack, 0, 0},
    {13, FrameVisibility, 1, 0}, {20, FrameVoice, 15, 0}, {41, FrameDamage, 5, 5},
    {41, FrameBeginAttack, 0x1a11000, 0x40000}, {42, FrameSound, 63, 0},
    {44, FrameVoice, 17, 0}, {46, FrameEndAttack, 0, 0}, {70, FrameCamera, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameFourth[] = {
    {17, FrameVisibility, 1, 1}, {17, FrameDamage, 7, 7}, {17, FrameBeginAttack, 1, 0x10000},
    {21, FrameVoice, 17, 0}, {22, FrameDamage, 7, 7}, {22, FrameBeginAttack, 1, 0x10000},
    {23, FrameRandomSound, 1, 1}, {25, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0},
    {30, FrameEffect, 4, 1}, {30, FrameFootstep, 6, 0}, {30, FrameShake, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameOpening[] = {
    {19, FrameDamage, 10, 10}, {19, FrameBeginAttack, 0x10004, 0xc0000},
    {20, FrameSound, 63, 0}, {21, FrameVoice, 16, 0}, {24, FrameEndAttack, 0, 0},
    {50, FrameEffect, 4, 1}, {50, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameReverse[] = {
    {15, FrameSound, 63, 0}, {17, FrameDamage, 10, 10},
    {17, FrameBeginAttack, 0x10009, 0x40000}, {18, FrameVoice, 16, 0}, {20, FrameEffect, 1, 3},
    {20, FrameFootstep, 2, 0}, {23, FrameEndAttack, 0, 0}, {23, FrameShake, 1, 0},
    {53, FrameSound, 24, 0}, {72, FrameEffect, 4, 1}, {72, FrameFootstep, 6, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuReverse[] = {
    {6, FrameEffect, 1, 2}, {6, FrameFootstep, 2, 0}, {9, FrameDamage, 10, 10},
    {9, FrameBeginAttack, 0xa10001, 0xc0000}, {10, FrameSound, 63, 0}, {11, FrameVoice, 16, 0},
    {16, FrameShake, 1, 0}, {16, FrameEndAttack, 0, 0}, {24, FrameEffect, 1, 3},
    {24, FrameFootstep, 2, 0}, {27, FrameEffect, 1, 2}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuFirst[] = {
    {6, FrameEffect, 1, 3}, {10, FrameSound, 58, 0}, {10, FrameVoice, 16, 0},
    {13, FrameEffect, 1, 2}, {13, FrameFootstep, 4, 0}, {14, FrameDamage, 7, 7},
    {14, FrameBeginAttack, 0xac0000, 0x20000}, {19, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuSecond[] = {
    {13, FrameEffect, 1, 3}, {13, FrameFootstep, 2, 0}, {16, FrameDamage, 10, 10},
    {16, FrameBeginAttack, 0xac0000, 0xa0000}, {16, FrameSound, 58, 0}, {16, FrameVoice, 16, 0},
    {22, FrameEndAttack, 0, 0}, {57, FrameEffect, 1, 3}, {57, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

void readRikimaruFinish(Actor *actor)
{
    if (actor->queuedInput & 3) {
        actor->attack.followup = ChainAction58;
        actor->attack.nextInput = idleActor;
        actor->attack.readInput = idleActor;
    } else if (useDirectionalAttack(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 126;
        actor->attack.nextInput = readQueuedChain;
        actor->attack.nextWindow = &rikimaruWindows[5];
        actor->attack.nextPhase = 6;
        actor->attack.followup = ChainContinue;
    }
}

void readRikimaruThird(Actor *actor)
{
    if (!tryChainAction(actor)) {
        if (activeSkills[actor->playerIndex] & OpeningCombo) {
            if (actor->pressedButtons & ButtonX) {
                if (!useDirectionalAttack(actor)) {
                    actor->attack.animation = 120;
                    actor->attack.nextInput = readRikimaruFinish;
                    actor->attack.readInput = pollChainAction;
                    actor->attack.nextWindow = &rikimaruWindows[2];
                    actor->attack.nextPhase = 3;
                    actor->attack.followup = ChainContinue;
                    actor->slideSpeed = 8.0f;
                } else {
                    actor->attack.animation = 124;
                    actor->attack.nextInput = readQueuedChain;
                    actor->attack.readInput = pollChainAction;
                    actor->attack.nextWindow = &rikimaruWindows[4];
                    actor->attack.nextPhase = 5;
                    actor->attack.followup = ChainContinue;
                    actor->slideSpeed = 7.0f;
                }
            }
        } else if (actor->pressedButtons & ButtonX) {
            actor->attack.animation = 120;
            actor->attack.nextInput = readRikimaruFinish;
            actor->attack.readInput = pollChainAction;
            actor->attack.nextWindow = &rikimaruWindows[2];
            actor->attack.nextPhase = 3;
            actor->attack.followup = ChainContinue;
            actor->slideSpeed = 8.0f;
        }
    }
}

void readRikimaruSecond(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        if (!useDirectionalAttack(actor)) {
            actor->attack.animation = 118;
            actor->attack.nextInput = readRikimaruThird;
            actor->attack.readInput = pollChainAction;
            actor->attack.nextWindow = &rikimaruWindows[1];
            actor->attack.nextPhase = 2;
            actor->attack.followup = ChainContinue;
        } else {
            actor->attack.animation = 122;
            actor->attack.nextInput = readQueuedChain;
            actor->attack.readInput = pollChainAction;
            actor->attack.nextWindow = &rikimaruWindows[3];
            actor->attack.nextPhase = 4;
            actor->attack.followup = ChainContinue;
            actor->slideSpeed = 8.0f;
        }
    }
}

void rikimaruCombo(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        for (i = 0; i < 3; ++i)
            actor->attack.counters[i] = 0;
        actor->attack.delay = 0;
        actor->attack.unknown70c = 0;
        actor->attack.blend = 0;
        actor->attack.holdTime = 0;
        actor->attack.hitPlayer = 0;
        actor->attack.autoAim = 1;
        actor->attack.nextWindow = rikimaruWindows;
        if ((actor->buttons & RightTrigger) && useReverseAttack(actor)) {
            actor->attack.animation = 117;
            actor->attack.readInput = idleActor;
            actor->events = rikimaruReverse;
        } else {
            actor->attack.animation = 116;
            actor->attack.readInput = readRikimaruSecond;
            actor->events = rikimaruFirst;
        }
        break;
    case 2:
        actor->events = rikimaruSecond;
        break;
    case 3:
        actor->events = rikimaruThird;
        break;
    case 4:
        if (useAlternatePlayerMoves(actor))
            actor->events = rikimaruAltLunge;
        else
            actor->events = rikimaruLunge;
        if (actor->lighting.frame >= 10 && actor->lighting.frame <= 22) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
            actor->slideSpeed *= 0.93f;
        }
        break;
    case 5:
        actor->events = rikimaruOpening;
        if (actor->lighting.frame >= 16 && actor->lighting.frame <= 34) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
            actor->slideSpeed *= 0.94f;
        }
        break;
    case 6:
        if (useAlternatePlayerMoves(actor))
            actor->events = rikimaruAltFinish;
        else
            actor->events = rikimaruFinish;
        if (actor->lighting.frame >= 7 && actor->lighting.frame <= 17) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
            actor->slideSpeed *= 0.93f;
        }
        break;
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

void readAlternateSecond(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 117;
        actor->attack.readInput = idleActor;
        actor->attack.nextInput = idleActor;
        actor->attack.nextWindow = &alternateWindows[1];
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
    }
}

void alternateCombo(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
        actor->attack.readInput = readAlternateSecond;
        actor->attack.nextWindow = alternateWindows;
        for (i = 0; i < 3; ++i)
            actor->attack.counters[i] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.blend = 0;
        actor->events = alternateFirst;
        break;
    case 2:
        actor->events = alternateSecond;
        break;
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

void readWeapon5Third(Actor *actor)
{
    if (!tryChainMovement(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 123;
        actor->attack.readInput = idleActor;
        actor->attack.nextInput = idleActor;
        actor->attack.nextWindow = &weapon5Windows[2];
        actor->attack.nextPhase = 3;
        actor->attack.followup = ChainContinue;
    }
}

void readWeapon5Second(Actor *actor)
{
    if (!tryChainMovement(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 121;
        actor->attack.readInput = idleActor;
        actor->attack.nextInput = readWeapon5Third;
        actor->attack.nextWindow = &weapon5Windows[1];
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
    }
}

void rikimaruComboWithWeapon5(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 119;
        actor->attack.readInput = readWeapon5Second;
        actor->attack.nextWindow = weapon5Windows;
        for (i = 0; i < 3; ++i)
            actor->attack.counters[i] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.blend = 0;
        actor->events = weapon5First;
        break;
    case 2:
        actor->events = weapon5Second;
        break;
    case 3:
        actor->events = weapon5Third;
        break;
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

void readAyameFinish(Actor *actor)
{
    if (actor->queuedInput & 3) {
        actor->attack.followup = ChainAction58;
        actor->attack.nextInput = idleActor;
        actor->attack.readInput = idleActor;
    } else if ((activeSkills[actor->playerIndex] & OpeningCombo) &&
               (actor->pressedButtons & ButtonX) && useDirectionalAttack(actor)) {
        actor->attack.animation = 124;
        actor->attack.nextInput = idleActor;
        actor->attack.nextWindow = &ayameWindows[5];
        actor->attack.nextPhase = 6;
        actor->attack.followup = ChainContinue;
    }
}

void readAyameFourth(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        if (useDirectionalAttack(actor)) {
            actor->attack.animation = 121;
            actor->attack.readInput = pollChainAction;
            actor->attack.nextInput = readQueuedChain;
            actor->attack.nextWindow = &ayameWindows[6];
            actor->attack.nextPhase = 7;
            actor->attack.followup = ChainContinue;
        } else {
            actor->attack.animation = 122;
            actor->attack.readInput = pollChainAction;
            actor->attack.nextInput = readAyameFinish;
            actor->attack.nextWindow = &ayameWindows[3];
            actor->attack.nextPhase = 4;
            actor->attack.followup = ChainContinue;
        }
    }
}

void readAyameThird(Actor *actor)
{
    // Only the Japanese release lets Ayame branch after two hits.
    if (releaseLanguage == Japanese) {
        if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
            if (useDirectionalAttack(actor)) {
                actor->attack.animation = 119;
                actor->attack.nextInput = readQueuedChain;
                actor->attack.readInput = pollChainAction;
                actor->attack.nextWindow = &ayameWindows[4];
                actor->attack.nextPhase = 5;
                actor->attack.followup = ChainContinue;
            } else {
                actor->attack.animation = 120;
                actor->attack.nextInput = readAyameFourth;
                actor->attack.readInput = pollChainAction;
                actor->attack.nextWindow = &ayameWindows[2];
                actor->attack.nextPhase = 3;
                actor->attack.followup = ChainContinue;
            }
        }
    } else if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 120;
        actor->attack.nextInput = readAyameFourth;
        actor->attack.readInput = pollChainAction;
        actor->attack.nextWindow = &ayameWindows[2];
        actor->attack.nextPhase = 3;
        actor->attack.followup = ChainContinue;
    }
}

void readAyameSecond(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 118;
        actor->attack.readInput = pollChainAction;
        actor->attack.nextInput = readAyameThird;
        actor->attack.nextWindow = &ayameWindows[1];
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
    }
}

void ayameCombo(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        for (i = 0; i < 3; ++i)
            actor->attack.counters[i] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.blend = 0;
        if ((actor->buttons & RightTrigger) && useReverseAttack(actor)) {
            actor->attack.animation = 125;
            actor->attack.readInput = idleActor;
            actor->attack.nextWindow = ayameWindows;
            actor->events = ayameReverse;
        } else {
            actor->attack.animation = 116;
            actor->attack.readInput = readAyameSecond;
            actor->attack.nextWindow = ayameWindows;
            actor->events = ayameFirst;
            actor->slideSpeed = 8.5f;
        }
        break;
    case 2:
        actor->events = ayameSecond;
        if (actor->lighting.frame <= 16) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
            actor->slideSpeed *= 0.94f;
        }
        break;
    case 3:
        actor->events = ayameThird;
        break;
    case 4:
        actor->events = ayameFourth;
        break;
    case 5:
        actor->events = ayameEarlyFinish;
        break;
    case 6:
        actor->events = ayameOpening;
        break;
    case 7:
        actor->events = ayameLateFinish;
        break;
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

// Tesshu's third X hands off to a separate action at the window boundary.
void readTesshuFinish(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.followup = ChainAction57;
        actor->attack.nextInput = readQueuedChain;
        actor->attack.readInput = readQueuedChain;
        actor->attack.nextWindow = &tesshuWindows[2];
    }
}

void readTesshuSecond(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 117;
        actor->attack.readInput = pollChainAction;
        actor->attack.nextInput = readTesshuFinish;
        actor->attack.nextWindow = &tesshuWindows[1];
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->slideSpeed = 3.0f;
    }
}

void tesshuCombo(Actor *actor)
{
    int i;
    switch (actor->phase) {
    case 0:
        for (i = 0; i < 3; ++i)
            actor->attack.counters[i] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.unknown70c = 0;
        actor->attack.blend = 0;
        actor->attack.holdTime = 0;
        actor->attack.hitPlayer = 0;
        if ((actor->buttons & RightTrigger) && useReverseAttack(actor)) {
            actor->attack.animation = 122;
            actor->attack.readInput = idleActor;
            actor->attack.nextWindow = tesshuWindows;
            actor->events = tesshuReverse;
        } else {
            actor->attack.animation = 116;
            actor->attack.readInput = readTesshuSecond;
            actor->attack.nextWindow = tesshuWindows;
            actor->events = tesshuFirst;
            actor->slideSpeed = 3.0f;
        }
        break;
    case 1: case 2:
        switch (actor->animation) {
        case 116:
            if (actor->lighting.frame >= 4 && actor->lighting.frame <= 14) {
                scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
                actor->slideSpeed *= 0.9f;
            }
            break;
        case 117:
            actor->events = tesshuSecond;
            if (actor->lighting.frame >= 4 && actor->lighting.frame <= 14) {
                scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
                actor->slideSpeed *= 0.9f;
            }
            break;
        }
        break;
    }
    playFrameEvents(actor, actor->events);
    stepAttackChain(actor);
}

// Three unused lists follow Ayame's active chain. Each ends at frame 255.
DATA_SECTION AttackWindow ayameEndWindow[] = {{255, 0, 2}};
DATA_SECTION AttackWindow ayameExtraWindows[2][2] = {
    {{28, 45, 2}, {255, 0, 2}},
    {{25, 37, 2}, {255, 0, 2}}
};
