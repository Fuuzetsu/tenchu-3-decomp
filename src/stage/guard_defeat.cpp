#include "enemy.h"
#include "guard_defeat.h"
#include "item_actions.h"
#include "item_manager.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent selfHitDefault[] = {
    {30, FrameRandomSound, 1, 0}, {38, FrameDamage, 20, 20},
    {38, FrameBeginAttack, 129, 0x10000}, {40, FrameSound, 49, 0}, {42, FrameVoice, 9, 0},
    {51, FrameEndAttack, 0, 0}, {157, FrameEffect, 4, 1}, {157, FrameFootstep, 6, 0},
    {170, FrameEffect, 4, 1}, {170, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent selfHit24[] = {
    {30, FrameRandomSound, 1, 0}, {38, FrameDamage, 20, 20},
    {38, FrameBeginAttack, 129, 0x10000}, {40, FrameSound, 49, 0}, {42, FrameVoice, 9, 0},
    {51, FrameEndAttack, 0, 0}, {157, FrameEffect, 4, 1}, {157, FrameFootstep, 6, 0},
    {170, FrameEffect, 4, 1}, {170, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent selfHit17Or21[] = {
    {30, FrameRandomSound, 1, 0}, {38, FrameDamage, 20, 20},
    {38, FrameBeginAttack, 129, 0x10000}, {40, FrameSound, 49, 0}, {42, FrameVoice, 9, 0},
    {51, FrameEndAttack, 0, 0}, {157, FrameEffect, 4, 1}, {157, FrameFootstep, 6, 0},
    {170, FrameEffect, 4, 1}, {170, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent selfHitUnarmed[] = {
    {38, FrameDamage, 20, 20}, {38, FrameBeginAttack, 129, 0x10000}, {40, FrameSound, 49, 0},
    {42, FrameVoice, 9, 0}, {51, FrameEndAttack, 0, 0}, {157, FrameEffect, 4, 1},
    {157, FrameFootstep, 6, 0}, {170, FrameEffect, 4, 1}, {170, FrameFootstep, 6, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent itemDefeatEvents[] = {
    {151, FrameSound, 13, 0}, {158, FrameVoice, 8, 0}, {207, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent blastDefeatEvents[] = {
    {11, FrameSound, 26, 0}, {60, FrameSound, 67, 0}, {138, FrameSound, 65, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent blastDefeat43Events[] = {
    {33, FrameSound, 0xc83, 0}, {169, FrameSound, 0xc83, 0}, {-1, FrameEnd, ~0u, ~0u}
};

// Action 94 uses the guard as the damage record and credits its target.
#define SELF_HIT()                                       \
    actor->impact.source = actor;                        \
    actor->impact.source->damageFlags = 0;               \
    actor->impact.source->damage = 1000.0f;              \
    amount = actor->impact.source->damage;               \
    damageActor(actor, amount, actor->enemyTarget)

void guardSelfHit(Actor *actor)
{
    float amount;
    Vec4 cut;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        playActorAnimation(actor, 224, 8);
        actor->lighting.motionFlags |= 1;
        switch (actor->attachment->id) {
        default:
            actor->events = selfHitDefault;
            actor->defeatDelay = 110;
            break;
        case 24:
            actor->events = selfHit24;
            actor->defeatDelay = 88;
            break;
        case 17:
        case 21:
            actor->events = selfHit17Or21;
            actor->defeatDelay = 75;
            break;
        case 0:
            actor->events = selfHitUnarmed;
            actor->defeatDelay = 120;
        }
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= actor->defeatDelay) {
            SELF_HIT();
            displayActorHealth(actor, 0, 0, actorEffect(actor) ? 1 : 0);
            if (actor->attachment->id == 15 || actor->attachment->id == 12) {
                actor->defeatDelay = 150;
                actor->phaseFrame = 8;
            } else if (actor->attachment->id == 17) {
                actor->defeatDelay = 156;
                actor->phaseFrame = 10;
            } else {
                actor->phaseFrame = 0;
            }
            actor->phase = 2;
        }
    case 2:
        if (actor->lighting.frame >= actor->defeatDelay) {
            if (actor->phaseFrame) {
                cut.x = -sine(actor->lighting.rotation.y);
                cut.z = -cosine(actor->lighting.rotation.y);
                cut.y = cut.w = 0;
                createCutEffect(actor, &actor->lighting, actor->phaseFrame, &cut, 2);
                playActorSound(1, actor);
            }
            actor->phase = 3;
        }
    case 3:
        playFrameEvents(actor, actor->events);
        if (stepActorDrop(actor, 2, 0.7f)) {
            finishActorDrop(actor);
            actor->stateFlags = 0x80;
            setActorAction(actor, 24);
        }
    }
}

void giveDefeatItem(Actor *actor)
{
    actor->actionItem = spawnItem(actor, 3, 0);
    if (actor->actionItem)
        actor->actionItem->flags |= 0x10000;
}

void guardItemDefeat(Actor *actor)
{
    float amount;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        playActorAnimation(actor, 224, 8);
        actor->lighting.motionFlags |= 1;
        actor->events = itemDefeatEvents;
        actor->defeatDelay = 51;
        startActorDrop(actor);
        actor->actionItem = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= actor->defeatDelay) {
            actor->actionItem = 0;
            giveDefeatItem(actor);
            actor->defeatDelay = 135;
            ++actor->phase;
        }
    case 2:
        if (actor->lighting.frame >= actor->defeatDelay) {
            if (actor->actionItem)
                dropWorldItem(actor->actionItem);
            actor->defeatDelay = 180;
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame >= actor->defeatDelay) {
            SELF_HIT();
            displayActorHealth(actor, 0, 0, 1);
            ++actor->phase;
        }
    case 4:
        playFrameEvents(actor, actor->events);
        if (stepActorDrop(actor, 2, 0.7f)) {
            finishActorDrop(actor);
            actor->stateFlags = 0x80;
            setActorAction(actor, 24);
        }
    }
}

void giveTwinBlastItems(Actor *actor)
{
    actor->actionItem = spawnItem(actor, 9, 11);
    actor->interactionItem = spawnItem(actor, 9, 11);
    actor->interactionItem->joint = 5;
}

void retireBlastItems(Actor *actor)
{
    if (actor->actionItem) {
        retireWorldItem(actor->actionItem);
        actor->actionItem = 0;
    }
    if (actor->interactionItem) {
        retireWorldItem(actor->interactionItem);
        actor->interactionItem = 0;
    }
}

void guardBlastDefeat(Actor *actor)
{
    float amount;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        playActorAnimation(actor, 224, 8);
        actor->lighting.motionFlags |= 1;
        if (actor->lighting.modelId == 43) {
            actor->events = blastDefeat43Events;
            actor->defeatDelay = 65;
        } else {
            actor->events = blastDefeatEvents;
            actor->defeatDelay = 52;
        }
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= actor->defeatDelay) {
            actor->actionItem = 0;
            giveBlastItem(actor);
            if (actor->lighting.modelId == 43)
                actor->defeatDelay = 170;
            else
                actor->defeatDelay = 150;
            actor->phase = 2;
        }
    case 2:
        if (actor->lighting.frame >= actor->defeatDelay) {
            retireBlastItems(actor);
            if (actor->lighting.modelId == 43)
                actor->defeatDelay = 180;
            else
                actor->defeatDelay = 150;
            actor->phase = 3;
        }
    case 3:
        playFrameEvents(actor, actor->events);
        if (stepActorDrop(actor, 2, 0.7f)) {
            SELF_HIT();
            displayActorHealth(actor, 0, 0, actorEffect(actor) ? 1 : 0);
            finishActorDrop(actor);
            createGuardBlast(actor);
        }
    }
}

void giveBlastItem(Actor *actor)
{
    actor->actionItem = spawnItem(actor, 9, 11);
}
