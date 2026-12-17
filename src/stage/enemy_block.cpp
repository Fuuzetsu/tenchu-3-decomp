#include "enemy_combo.h"
#include "enemy_behavior.h"

#define BLOCK_INPUT(name, chance)                                    \
    void name(Actor *actor)                                          \
    {                                                                \
        if (!enemyMode) {                                            \
            actor->buttons = 0;                                      \
            if (actor->combatFlags & AlertStance)                    \
                actor->buttons = randomBelow(100) < chance ? ButtonB : 0; \
        }                                                            \
    }

BLOCK_INPUT(chooseEm02Block, 80)
BLOCK_INPUT(chooseEm10Block, 75)
BLOCK_INPUT(chooseEm23Block, 90)

void chooseEm05Block(Actor *actor)
{
    int chance = 0;
    switch (actor->type->attachmentId) {
    case 29:
        chance = 80;
        break;
    case 24:
        return;
    case 17:
        chance = 70;
    }
    if (!enemyMode && (actor->combatFlags & AlertStance))
        actor->buttons = randomBelow(100) < chance ? ButtonB : 0;
}

void chooseEm11Block(Actor *actor)
{
    int chance = 0;
    if (!enemyMode) {
        switch (actor->type->attachmentId) {
        case 21:
            chance = 30;
            break;
        case 22:
            chance = 70;
        }
        actor->buttons = 0;
        if (actor->combatFlags & AlertStance)
            actor->buttons = randomBelow(100) < chance ? ButtonB : 0;
    }
}

void chooseEm18Block(Actor *actor)
{
    int chance = 0;
    switch (actor->type->attachmentId) {
    case 15:
        chance = 80;
        break;
    case 24:
        return;
    case 17:
        chance = 70;
    }
    if (!enemyMode && (actor->combatFlags & AlertStance))
        actor->buttons = randomBelow(100) < chance ? ButtonB : 0;
}

void chooseEm00Block(Actor *actor)
{
    int chance = 0;
    switch (actor->type->attachmentId) {
    case 15:
        chance = 80;
        break;
    case 24:
        actor->buttons = 0;
        return;
    case 17:
        chance = 70;
    }
    if (!enemyMode && (actor->combatFlags & AlertStance))
        actor->buttons = randomBelow(100) < chance ? ButtonB : 0;
}
