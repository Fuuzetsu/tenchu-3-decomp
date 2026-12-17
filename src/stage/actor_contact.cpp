#include "actor_contact.h"
#include "body_list.h"
#include "screen.h"

int contactPriority(Actor *actor)
{
    int priority = 0;
    if (actor->type->contactClass == 2)
        priority += 2;
    if (isPlayerActor(actor))
        ++priority;
    return priority;
}

void yieldToContact(Actor *actor, CollisionBody *other)
#include "contact_push.inl"

#define RESIST_CONTACT
void resistContact(Actor *actor, CollisionBody *other)
#include "contact_push.inl"
#undef RESIST_CONTACT

#define ADJUST_MOVEMENT()                                     \
    if (contactPriority(actor) > contactPriority((Actor *)body)) \
        resistContact(actor, body);                             \
    else                                                       \
        yieldToContact(actor, body)

#define TOUCH_PLAYER()                              \
    if (body) {                                     \
        ADJUST_MOVEMENT();                          \
        if (!(actor->combatFlags & 0x8000000))      \
            actor->combatFlags |= PlayerContact;    \
    }

void resolveActorContacts(Actor *actor)
{
    short kind;
    float difference;
    CollisionBody *body;
    if (actor->combatFlags & 64)
        return;
    addDisplacement(&actor->position, &actor->stagePosition, &actor->movement);
    actor->position.w = 1;
    body = findOtherContact(actor, &kind);
    if (body && body->category >= 100 && body->category < 10000) {
        ADJUST_MOVEMENT();
        actor->combatFlags |= OtherActorContact;
        difference = absoluteValue(body->rotation.y - actor->rotation.y);
        if (difference >= 2.792527f && difference <= 3.4906585f)
            actor->combatFlags |= HeadOnContact;
        else
            actor->combatFlags &= ~HeadOnContact;
    }
    body = contactPlayerOne(actor, &kind);
    TOUCH_PLAYER()
    if (gameFlags & SplitScreen) {
        body = contactPlayerTwo(actor, &kind);
        TOUCH_PLAYER()
    }
}

void resolvePlayerContacts(Actor *actor)
{
    short kind;
    CollisionBody *body;
    addDisplacement(&actor->position, &actor->stagePosition, &actor->movement);
    if (actor->flags & 64) {
        actor->position.x -= sine(actor->lighting.rotation.y) * actor->forwardOffset;
        actor->position.z -= cosine(actor->lighting.rotation.y) * actor->forwardOffset;
    }
    actor->position.w = 1;
    actor->combatFlags &= ~OtherActorContact;
    actor->combatFlags &= ~PlayerContact;
    if (actor->combatFlags & 64)
        return;
    if (gameFlags & SplitScreen) {
        if (!actor->playerIndex)
            body = contactPlayerTwo(actor, &kind);
        else
            body = contactPlayerOne(actor, &kind);
        if (body) {
            ADJUST_MOVEMENT();
            if (!(actor->combatFlags & 0x8000000))
                actor->combatFlags |= PlayerContact;
            return;
        }
    }
    body = findContact(actor, &kind);
    if (body && body->category >= 100 && body->category < 10000) {
        ADJUST_MOVEMENT();
        if (!(((Actor *)body)->combatFlags & 0x8000000))
            ((Actor *)body)->combatFlags |= PlayerContact;
    }
}
