#include "defeat.h"
#include "actor_events.h"
#include "blood_effects.h"
#include "enemy.h"
#include "frame_effects.h"
#include "item_loss.h"
#include "revival.h"
#include "screen.h"
#include "session_packet.h"
#include "stage_items.h"
#include "stealth_gauge.h"
#include "vanish.h"

void stealthDefeatAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->alertState = 0;
        actor->phaseFrame = 0;
        startActorDrop(actor);
        if (!isPlayerActor(actor)) {
            if (!(actor->changeFlags & 4)) {
                --stageActors.activeEnemies;
                ++stageActors.defeatedEnemies;
            }
            if (actor->lighting.modelId == 44) {
                actor->previousHealth = 0;
                displayActorHealth(actor, 0, 0, actorEffect(actor) ? 1 : 0);
                createDeathAura(&actor->lighting);
                actor->removeRequested = 1;
                break;
            }
        }
        actor->combatFlags |= 64;
        detachActor(actor);
        ++actor->phase;
        break;
    case 1:
        stepDefeat(actor);
    }
}

// The caller tests each occupied slot in split screen. The item code
// survives in both calls even though the retail check ignores it.
#define DROP_EQUIPMENT(code)                                      \
    if (gameFlags & SplitScreen) {                                \
        if (skipEquipmentDrop(playerActors[0], code) &&            \
            skipEquipmentDrop(playerActors[1], code))              \
            break;                                                 \
    } else {                                                       \
        if (skipEquipmentDrop(playerActors[0], code))              \
            break;                                                 \
    }                                                              \
    spawnEquipment(actor->attachment, &s.origin, code)

#define VANISH_MODELS case 40: case 41: case 42: case 55: case 56: case 57:

void stepDefeat(Actor *actor)
{
    struct {
        Vec4 origin;
        int attacker, category;
        Vec4 point;
    } s;
    switch (actor->phaseFrame) {
    case 0:
        s.category = actor->category;
        if (actor->lastAttacker) {
            s.attacker = actor->lastAttacker->category;
            if (s.attacker >= 1 && s.attacker <= 4 && s.category >= 100 && s.category <= 500)
                lowerGauge(-1, 0);
        }
        actor->stateFlags = 0x80;
        ++actor->phaseFrame;
    case 1:
        if (stepActorDrop(actor, 5, 0.2f)) {
            finishActorDrop(actor);
            jointPosition(&s.point, &actor->lighting, actor->category == 3400 ? 10 : 20);
            if (actor->category != 3400)
                s.point.y = FLOAT_COMPONENT(actor->lighting.position.y);
            s.point.w = 1;
            if (modelHasCutSound(actor->lighting.modelId))
                startDeathEffect(&s.point);
            actor->postAction = idleActor;
            actor->alertState = 16;
            actor->targetDistance = 10000000;
            actor->lighting.flags |= 0x80080;
            clearAttachmentHighlight(actor->attachment);
            if (!isPlayerActor(actor) && actor->category < 9000 &&
                (actor->category < 3000 || actor->category > 3400))
                registerFallenActor(actor);
            actor->defeatDelay = gameFlags & Timing50Hz ? 50 : 60;
            ++actor->phaseFrame;
            actor->stateFlags = 0x8000;
            actor->drops.phase = 0;
            playModelChannel(&actor->lighting, 0, 2, 0);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->combatFlags |= 64;
            detachActor(actor);
        }
        break;
    case 2:
        if (!dropDefeatedInventory(actor))
            break;
        if (!isPlayerActor(actor)) {
            jointPosition(&s.origin, &actor->lighting, 1);
            switch (actor->attachment->id) {
            case 24:
                if (actor->lighting.modelId != 40)
                    spawnEquipment(actor->attachment, &s.origin, ItemCodeBase + ItemId::Bow);
                break;
            case 17:
                DROP_EQUIPMENT(10032);
                break;
            case 21:
                DROP_EQUIPMENT(10047);
            }
        }
        switch (actor->lighting.modelId) {
        VANISH_MODELS
            createVanish(&actor->lighting);
            playActorSound(0xd89, actor);
        }
        ++actor->phaseFrame;
    case 3:
        if (actor->defeatDelay-- > 0)
            break;
        ++actor->phaseFrame;
    case 4:
        actor->combatFlags &= 0x7cfcffff;
        ++actor->phaseFrame;
        if (!tryRevival(actor) && !(missionFlags & 2)) {
            actor->requests |= gameFlags & SplitScreen ? 4 : 1;
            if (onlineSessionActive())
                queueSessionSignal(64 << actor->playerIndex);
        }
        switch (actor->lighting.modelId) {
        VANISH_MODELS
            actor->removeRequested = 1;
            return;
        case 54:
            breakModelApart(&actor->lighting);
        }
    case 5:
        if (!(actor->flags & 0x20000000)) {
            actor->phaseFrame = 100;
            break;
        }
        trackDeath(actor);
        ++actor->phaseFrame;
        break;
    case 6:
        if (!(actor->stateFlags & 0x200))
            break;
        actor->flags |= 0x40000;
        actor->flags &= ~0x20000000;
        actor->dropSpeed = gameFlags & Timing50Hz ? 0.0f : 0.0f;
        ++actor->phaseFrame;
    case 7:
        actor->behaviorTimer = 0;
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x40060000;
            actor->stateFlags &= ~0x200;
            actor->phaseFrame = 5;
            break;
        }
        actor->dropSpeed += gameFlags & Timing50Hz ? 0.96000004f : 0.8f;
        actor->movement.y += actor->dropSpeed;
    }
    if (actor->phaseFrame >= 2) {
        switch (actor->lighting.modelId) {
        VANISH_MODELS
            actor->lighting.lightScale.x -= 128.0f / (gameFlags & Timing50Hz ? 16 : 20);
            if (actor->lighting.lightScale.x < 0)
                actor->lighting.lightScale.x = 0;
            actor->lighting.lightScale.y = actor->lighting.lightScale.z = actor->lighting.lightScale.x;
        }
    }
}
