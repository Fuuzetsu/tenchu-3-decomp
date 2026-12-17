#include "equipment.h"
#include "actor_commands.h"
#include "actor_profiles.h"
#include "attachment.h"
#include "character.h"
#include "item_actions.h"
#include "item_use.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION ActorFrameEvent rikimaruReturn[] = {
    {10, FrameSound, 57, 0}, {23, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruSwap[] = {
    {24, FrameSound, 57, 0}, {31, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruAlternate[] = {
    {10, FrameSound, 57, 0}, {23, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameReturn[] = {
    {5, FrameSound, 24, 0}, {58, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameSwap[] = {
    {6, FrameSound, 57, 0}, {58, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameAlternate[] = {
    {5, FrameSound, 24, 0}, {58, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuReturn[] = {
    {10, FrameSound, 57, 0}, {23, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuAlternate[] = {
    {29, FrameSound, 57, 0}, {37, FrameSound, 29, 0}, {-1, FrameEnd, ~0u, ~0u}
};

#define CHANGE_MOTION(name, animation)                               \
    void name(Actor *actor) {                                        \
        switch (actor->phase) {                                      \
        case 0:                                                      \
            actor->cameraMode = 0;                                   \
            actor->flags |= 32;                                      \
            setActorAnchors(actor, 0);                               \
            playActorAnimation(actor, animation, 8);                  \
            ++actor->phase;                                          \
            break;                                                   \
        case 1:                                                      \
            playFrameEvents(actor, actor->events);                   \
            if (actor->flags & AnimationEnded) {                     \
                releaseActorAnchors(actor);                          \
                finishActorAction(actor, 34);                        \
            }                                                        \
        }                                                            \
    }

CHANGE_MOTION(switchEquipmentSet, 158)
CHANGE_MOTION(swapEquipmentModel, 113)

// The outgoing model determines which motion to play on the new set.
#define CHOOSE_MOTION(returnEvents, swapEvents)                       \
    if (actor->attachment->id == 17 || actor->attachment->id == 21) { \
        actor->updateAction = switchEquipmentSet;                     \
        actor->events = returnEvents;                                 \
    } else {                                                          \
        actor->updateAction = swapEquipmentModel;                     \
        actor->events = swapEvents;                                   \
    }

#define EQUIP(character, model)                                       \
    actor->animations = character##Animations;                         \
    actor->actionBlends = character##Blends;                           \
    actor->attachment = replaceAttachment(model, 5, actor->attachment)

#define PAY_HEALTH()                                                  \
    actor->previousHealth = actor->health;                             \
    actor->health -= 20.0f;                                           \
    if (actor->health < 1.0f)                                         \
        actor->health = 1.0f;                                         \
    healthAfterChange[actor->playerIndex] = actor->health;             \
    healthBeforeChange[actor->playerIndex] = actor->previousHealth

#define SELECT_ALTERNATE(character)                                   \
    actor->animations = character##AlternateAnimations;                \
    actor->actionBlends = character##AlternateBlends;                  \
    actor->events = character##Alternate

void changeEquipmentAction(Actor *actor)
{
    switch (actor->actionItemCode) {
    case 10034:
        CHOOSE_MOTION(rikimaruReturn, rikimaruSwap)
        if (actor->type->character == Rikimaru) {
            EQUIP(rikimaru, 1);
        } else {
            actor->animations = equipmentAnimations[actor->type->character - FirstEquipmentType];
            actor->actionBlends = equipmentBlends[actor->type->character - FirstEquipmentType];
            actor->attachment = replaceAttachment(actor->type->attachmentId, 5, actor->attachment);
            switch (actor->type->character) {
            case 86: case 99: case 101:
                initDirections(actor->directions, standardDirections);
            }
        }
        break;
    case 10035:
        actor->events = rikimaruReturn;
        CHOOSE_MOTION(rikimaruReturn, rikimaruSwap)
        if (actor->type->character == Rikimaru) {
            EQUIP(rikimaru, 4);
            PAY_HEALTH();
        }
        break;
    case 10036:
        actor->events = rikimaruReturn;
        CHOOSE_MOTION(rikimaruReturn, rikimaruSwap)
        if (actor->type->character == Rikimaru) {
            EQUIP(rikimaru, 5);
        }
        break;
    case 10037:
        actor->events = rikimaruReturn;
        CHOOSE_MOTION(ayameReturn, ayameSwap)
        if (actor->type->character == Ayame) {
            EQUIP(ayame, 20);
        }
        break;
    case 10038:
        actor->events = rikimaruReturn;
        CHOOSE_MOTION(ayameReturn, ayameSwap)
        if (actor->type->character == Ayame) {
            EQUIP(ayame, 6);
            PAY_HEALTH();
        }
        break;
    case 10039:
        actor->events = rikimaruReturn;
        CHOOSE_MOTION(ayameReturn, ayameSwap)
        if (actor->type->character == Ayame) {
            EQUIP(ayame, 7);
            applyTimedEffect(actor, 17, 120, 2, 0);
        }
        break;
    case 10040:
        if (actor->type->character == Tesshu) {
            EQUIP(tesshu, 3);
        }
        actor->events = tesshuReturn;
        actor->updateAction = switchEquipmentSet;
        break;
    case 10032:
        switch (actor->type->character) {
        case Rikimaru:
            SELECT_ALTERNATE(rikimaru);
            break;
        case Ayame:
            SELECT_ALTERNATE(ayame);
            break;
        case Tesshu:
            SELECT_ALTERNATE(tesshu);
            break;
        default:
            actor->animations = alternateEquipmentAnimations[actor->type->character - FirstEquipmentType];
            actor->actionBlends = alternateEquipmentBlends[actor->type->character - FirstEquipmentType];
            actor->events = rikimaruAlternate;
        }
        actor->attachment = replaceAttachment(17, 5, actor->attachment);
        actor->updateAction = switchEquipmentSet;
        switch (actor->type->character) {
        case 86: case 99: case 101:
            initDirections(actor->directions, alternateDirections);
        }
        break;
    case 10047:
        switch (actor->type->character) {
        case Rikimaru:
            SELECT_ALTERNATE(rikimaru);
            break;
        case Ayame:
            SELECT_ALTERNATE(ayame);
            break;
        case Tesshu:
            SELECT_ALTERNATE(tesshu);
        }
        actor->attachment = replaceAttachment(21, 5, actor->attachment);
        actor->updateAction = switchEquipmentSet;
        break;
    case ItemCodeBase + ItemId::Bow:
        if (actor->stateFlags & StateLowStance) {
            actor->updateAction = useLowBow;
            useLowBow(actor);
        } else {
            actor->updateAction = useBow;
            useBow(actor);
        }
    }
}

void drainEquipmentHealth(Actor *actor)
{
    if ((actor->attachment->id == 4 || actor->attachment->id == 6) &&
        actionItem(actor) != 10003 && actor->health >= 2.0f) {
        actor->previousHealth = actor->health;
        actor->health -= 1.0f / (gameFlags & Timing50Hz ? 50.0f : 60.0f);
        if (actorEffect(actor))
            playerStatus[actor->playerIndex] |= 33;
        else
            playerStatus[actor->playerIndex] |= 16;
        healthBeforeChange[actor->playerIndex] = actor->previousHealth;
        healthAfterChange[actor->playerIndex] = actor->health;
    }
}
