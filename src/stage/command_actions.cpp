#include "actor_commands.h"
#include "character.h"
#include "enemy.h"
#include "item_use.h"

int tryNinjaMindControl(Actor *actor)
{
    if ((activeSkills[actor->playerIndex] & NinjaMindControl) && (actor->buttons & RightTrigger)) {
        setActorAction(actor, 56);
        return 1;
    }
    return 0;
}

#define SELECT_ACTION(number)       \
    setActorAction(actor, number);  \
    return 1

int readActorInput(Actor *actor, int player)
{
    int i;
    unsigned bit;
    // The digital path reads pad zero even when called with player 1.
    actor->queuedInput = matchActorInput(&actor->inputHistory, actor, 0);
    if (!(actor->stateFlags & 0x200) && !(actor->flags & 32)) {
        bit = 1;
        for (i = 0; i < 32; ++i) {
            switch (actor->queuedInput & bit) {
            case 1: case 4:
                if (actor->buttons & Down) {
                    SELECT_ACTION(58);
                }
                break;
            case 2:
                if (actor->buttons & Up) {
                    SELECT_ACTION(59);
                }
                break;
            case 8:
                if (actor->buttons & Left) {
                    SELECT_ACTION(55);
                }
                break;
            case 16:
                if (actor->buttons & Right) {
                    SELECT_ACTION(56);
                }
                break;
            case 0x100:
                if (actor->buttons & Up) {
                    SELECT_ACTION(35);
                }
                break;
            case 0x200:
                if (actor->buttons & Up) {
                    SELECT_ACTION(36);
                }
                break;
            case 0x10000: SELECT_ACTION(19);
            case 0x20000: SELECT_ACTION(20);
            case 0x40000: SELECT_ACTION(21);
            case 0x80000: SELECT_ACTION(22);
            case 0x1000000: SELECT_ACTION(64);
            case 0x2000000: SELECT_ACTION(66);
            case 0x4000000: SELECT_ACTION(67);
            case 0x8000000: SELECT_ACTION(65);
            }
            bit <<= 1;
        }
    }
    return 0;
}

int readDirectionInput(Actor *actor, int player)
{
    int i;
    unsigned bit;
    if ((1 << actor->playerIndex) & controlLocks) {
        actor->queuedInput = 0;
        return 0;
    }
    actor->queuedInput = matchDirections(actor->directions, actor, player);
    if (!(actor->stateFlags & 0x200) && !(actor->flags & 32) && !(actor->buttons & WhiteButton)) {
        bit = 1;
        for (i = 0; i < 32; ++i) {
            switch (actor->queuedInput & bit) {
            case 1: case 2:
                // The helper already selected action 58 once.
                if (tryQueuedAttack58(actor)) {
                    if (!(actor->buttons & RightTrigger))
                        actor->lighting.rotation.y = actor->stickHeading;
                    SELECT_ACTION(58);
                }
                break;
            case 4:
                if (hasActorAction(actor, 59) && !(actor->buttons & RightTrigger)) {
                    actor->lighting.rotation.y = actor->stickHeading;
                    SELECT_ACTION(59);
                }
                break;
            case 8:
                if (tryNinjaMindControl(actor))
                    return 1;
                break;
            case 16:
                if (hasActorAction(actor, 59)) {
                    SELECT_ACTION(59);
                }
                break;
            case 0x100:
                if (hasActorAction(actor, 36)) {
                    if (!(actor->buttons & RightTrigger))
                        actor->lighting.rotation.y = actor->stickHeading;
                    SELECT_ACTION(36);
                }
            }
            bit <<= 1;
        }
    }
    return 0;
}
