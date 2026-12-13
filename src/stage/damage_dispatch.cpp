#include "damage_contact.h"
#include "enemy.h"
#include "equipment.h"
#include "fire_breath.h"
#include "guard.h"
#include "model.h"
#include "replay_effects.h"
#include "revival.h"
#include "screen.h"
#include "timed_flash.h"

// A handled contact returns 2. Effects-only and ignored contacts leave
// the current action running and return 0.
int checkActorDamage(Actor *actor)
{
    int kind, guard;
    CollisionBody *body;
    Actor *foe;
    struct {
        Actor *finisher;
        int attack;
        Actor *partner;
        int victim;
        Actor *holder;
        Vec4 handle;
        Actor *puppeteer, *attacker, *deflected;
        float angle;
        Vec4 delta;
        CollisionBody *incoming;
    } scene;
    Actor *breather;
    if (actor->flags & ActorInEvent)
        return 0;
    if (actor->damageGrace > 0)
        return 0;
    if (actor->stateFlags & 0x88000)
        return 0;
    body = actor->source;
    if (!body)
        return 0;
    if (!actor->contactType)
        return 0;
    if (actor->actorSerial == body->serial)
        return 0;
    if (inStage9FinalPhase(actor)) {
        if (actorDamageCategory(body->category) && (body->damageFlags & 0xf0000) != 0x60000) {
            foe = (Actor *)body;
            deflectAttack(foe, actor);
            createGuardCancel(foe->attachment, &foe->lighting, 6, 0);
        }
        return 0;
    }
    if (actor->category == 3400) {
        kind = actorDamageCategory(body->category) ? ActorAttack : NormalDamage;
    } else {
        kind = checkSpecialContact(actor, body);
        if (actor->lighting.modelId == 103 && actor->animation == 114 && kind == ActorAttack) {
            scene.incoming = actor->source;
            if (scene.incoming) {
                subtractPosition(&scene.delta, &actor->position, &actor->source->position);
                scene.angle = relativeAngle(-scene.delta.x, -scene.delta.z, actor->rotation.y + 3.1415927f);
                if (1.5707964f > absoluteValue(scene.angle) &&
                    (scene.incoming->damageFlags & 0xf0000) != 0x60000) {
                    scene.deflected = (Actor *)scene.incoming;
                    deflectAttack(scene.deflected, actor);
                    actor->lighting.renderFlags |= 0x800000;
                    return 0;
                }
            }
        }
    }
    switch (kind) {
    case NormalDamage:
        break;
    case SpecialReaction:
        recordActorHit(actor, body, 0);
        if (actor->playerIndex < 2) {
            actor->lighting.instance->setCloth(0);
            actor->lighting.renderFlags &= 0x7fffffff;
        }
        return 2;
    case IgnoreContact:
        return 0;
    default:
        scene.attacker = (Actor *)body;
        if (!(body->damageFlags & 0xf0000)) {
            switch (scene.attacker->attachment->id) {
            case 4: case 6:
                body->damageFlags |= 0x800;
                body->damage *= 1.75f;
                break;
            case 7:
                body->damageFlags |= 0x100;
                body->damage *= 0.6f;
            }
        }
        if (isPlayerActor(actor))
            kind = checkPlayerGuard(actor, body);
        else
            kind = checkEnemyGuard(actor, body);
        if (kind) {
            ((Actor *)body)->appearanceTimer = 0;
            switch (kind) {
            default:
                guard = 29;
                actor->lighting.renderFlags |= 0x800000;
                break;
            case GuardBroken:
                guard = 82;
                actor->lighting.renderFlags |= 0x800000;
                break;
            case AttackParried:
                guard = 86;
                deflectAttack((Actor *)body, actor);
                createGuardCancel(actor->attachment->id == 3 ? 0 : actor->attachment, &actor->lighting, 6, 0);
                break;
            case AlreadyParrying:
                switch (actor->lighting.modelId) {
                case 21:
                    break;
                default:
                    deflectAttack((Actor *)body, actor);
                }
                return 0;
            }
            recordActorHit(actor, body, 0);
            actor->actorSerial = body->serial;
            actor->lighting.rotation.y = headingTo(&body->position, &actor->position);
            setActorAction(actor, guard);
            setActorBehavior(actor, 6);
            return 2;
        }
    }
    kind = selectDamageReaction(actor, body);
    if (kind != NoReaction && kind != EffectsOnly) {
        recordActorHit(actor, body, 0);
        if ((body->damageFlags & 0x4000) && !(missionFlags & 2) && actor->health >= 1 && !stageActors.puppetActive) {
            scene.puppeteer = (Actor *)body;
            stageActors.puppetActive = 1;
            actor->flags9c = 1;
            createPuppet(&actor->lighting, &actor->health, gameFlags & Timing50Hz ? 400 : 480);
            jointPosition(&scene.handle, &scene.puppeteer->lighting, 19);
            createHandle(&scene.handle);
        }
    }

#define SELECT_ACTION(number) \
    setActorAction(actor, number); \
    setActorBehavior(actor, 6)
#define RECORD_HIT() \
    actor->lighting.rotation.x = 0; \
    actor->impact.reaction = 1; \
    actor->actorSerial = body->serial

    switch (kind) {
    case Flinch:
        RECORD_HIT();
        SELECT_ACTION(71);
        break;
    case Defeat:
        actor->lighting.rotation.x = 0;
        // Retail masks bit 8 then stores only the low byte.
        actor->impact.reaction = (unsigned char)(body->damageFlags & 0x100);
        if (isPlayerActor(actor))
            actor->bodyType = 0;
        actor->actorSerial = body->serial;
        SELECT_ACTION(23);
        break;
    case RepeatedHit:
        RECORD_HIT();
        ++actor->impact.impactFrame;
        if (actor->impact.impactFrame >= 4 || 1.0f > actor->health) {
            SELECT_ACTION(73);
        }
        break;
    case FireHit:
        RECORD_HIT();
        SELECT_ACTION(83);
        break;
    case ProneHit:
        actor->lighting.rotation.x = 0;
        actor->actorSerial = body->serial;
        SELECT_ACTION(72);
        break;
    case Launch:
        RECORD_HIT();
        SELECT_ACTION(73);
        break;
    case SpinHit:
        RECORD_HIT();
        SELECT_ACTION(85);
        break;
    case DropHit:
        RECORD_HIT();
        SELECT_ACTION(88);
        actor->flags &= ~0x2000000;
        break;
    case KnockBack:
        actor->lighting.rotation.x = 0;
        actor->impact.reaction = 1;
        actor->impact.count = 0;
        actor->actorSerial = body->serial;
        SELECT_ACTION(75);
        break;
    case RepeatKnockBack:
        actor->lighting.rotation.x = 0;
        ++actor->impact.count;
        actor->actorSerial = body->serial;
        SELECT_ACTION(75);
        break;
    case 8:
        break;
    case ResumeKnockBack:
        actor->lighting.rotation.x = 0;
        actor->impact.reaction = 0;
        ++actor->impact.count;
        actor->actorSerial = body->serial;
        SELECT_ACTION(75);
        break;
    case WallImpact:
        actor->lighting.rotation.x = 0;
        actor->actorSerial = body->serial;
        SELECT_ACTION(81);
        break;
    case PairedVictim:
        actor->lighting.rotation.x = 0;
        actor->actorSerial = body->serial;
        scene.holder = actor->shotTarget;
        if (stageActors.pairedAttackDelay <= 0) {
            actor->flags |= 0xa0;
            actor->flags &= ~0x2000040;
            actor->sharedAnimations = scene.holder->type->animations;
            actor->impact.source = scene.holder;
            actor->updateAction = scene.holder->type->actions[39];
            actor->action = 39;
            actor->impact.source = actor->shotTarget;
            actor->postAction = idleActor;
            actor->preAction = actor->postAction;
            actor->phase = 0;
            actor->lighting.renderFlags &= ~0x200000;
            endAttack(actor);
            actor->phaseFrame = 0;
        }
        break;
    case PairedAttack:
        actor->actorSerial = body->serial;
        scene.partner = actor->shotTarget;
        if (body->damageFlags & 1) {
            scene.attack = 52;
            scene.victim = 53;
        } else {
            if (body->damageFlags & 0xf0000) {
                if (scene.partner->category == 13000)
                    scene.partner = ((AttackBody *)actor->shotTarget)->owner;
                startPairedScene(scene.partner, actor);
                break;
            }
            scene.attack = 38;
            scene.victim = 39;
            actor->postAction = idleActor;
            actor->preAction = actor->postAction;
        }
        setActorAction(scene.partner, scene.attack);
        setActorBehavior(scene.partner, 6);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        actor->flags |= 0xa0;
        playModelChannel(&actor->lighting, 1, 2, 0);
        playModelChannel(&actor->lighting, 0, 0, 0);
        actor->sharedAnimations = scene.partner->type->animations;
        actor->impact.source = scene.partner;
        actor->impact.unknown6f5 = 0;
        setActorBehavior(actor, 6);
        actor->updateAction = scene.partner->type->actions[scene.victim];
        actor->action = scene.victim;
        actor->postAction = idleActor;
        actor->preAction = actor->postAction;
        actor->phase = 0;
        actor->phaseFrame = 0;
        actor->flags &= ~0x2080040;
        actor->impact.source = actor->shotTarget;
        endAttack(actor);
        actor->lighting.renderFlags &= ~0x200000;
        actor->stateFlags |= 0x80000;
        scene.partner->shotSubject = actor;
        scene.partner->shotTarget = actor->shotTarget;
        scene.partner->flags |= ActorInEvent;
        scene.partner->flags &= ~64;
        endAttack(scene.partner);
        break;
    case PairedFinish:
        actor->actorSerial = body->serial;
        scene.finisher = actor->shotTarget;
        scene.finisher->shotSubject = actor;
        scene.finisher->shotTarget = scene.finisher;
        scene.finisher->phaseFrame = 1;
        scene.finisher->flags &= ~64;
        startTimedFlash(2, 6);
        setActorBehavior(actor, 6);
        actor->sharedAnimations = scene.finisher->type->animations;
        actor->shotSubject = actor;
        actor->shotTarget = scene.finisher;
        actor->impact.source = scene.finisher;
        actor->impact.unknown6f5 = 0;
        actor->updateAction = scene.finisher->type->actions[53];
        actor->action = 53;
        actor->combatFlags |= 64;
        actor->stateFlags |= 0x80000;
        actor->phase = 0;
        actor->phaseFrame = 0;
        actor->flags |= ActorInEvent;
        actor->flags &= ~0x2080040;
        endAttack(actor);
        actor->lighting.renderFlags &= ~0x200000;
        actor->postAction = idleActor;
        actor->preAction = actor->postAction;
        break;
    case TimedHit:
        actor->lighting.rotation.x = 0;
        actor->actorSerial = body->serial;
        SELECT_ACTION(69);
        break;
    case BarrierHit:
        actor->lighting.rotation.x = 0;
        actor->actorSerial = body->serial;
        SELECT_ACTION(68);
        if (actor->shotTarget->category == 13000) {
            breather = ((AttackBody *)actor->shotTarget)->owner;
            if (breather->type->character == 31 || breather->type->character == 91)
                startBreathHitEffect(&actor->lighting, gameFlags & Timing50Hz ? 100 : 120);
        }
        break;
    case EffectsOnly:
        if (!(actor->category >= 3000 && actor->category < 5100) && (body->damageFlags & 0x100))
            applyTimedEffect(actor, 20, 0, 2, attackOwner(body));
        displayActorHealth(actor, (Actor *)body, 1, 0);
        return 0;
    default:
        return 0;
    }
    return 2;
}
