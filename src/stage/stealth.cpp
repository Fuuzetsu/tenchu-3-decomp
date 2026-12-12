#include "stealth.h"
#include "scene_actor.h"
#include "environment.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION int stealthAttacks[6] = {38, 42, 44, 40, 46, 48};
DATA_SECTION int stealthReactions[6] = {39, 43, 45, 41, 47, 49};

void drawScreenQuad(int depth, unsigned color, int blend, int option);

int prepareStealthVictim(Actor *victim, int action, Actor *attacker)
{
    victim->lighting.unknown17d = 0;
    victim->lighting.unknown17c = 0;
    victim->bodyType = 0;
    victim->previousHealth = victim->health;
    victim->healthBits = 0;
    victim->flags |= 32;
    playModelChannel(&victim->lighting, 1, 2, 0);
    playModelChannel(&victim->lighting, 0, 0, 0);
    victim->sharedAnimations = attacker->type->animations;
    victim->stealthPartner = attacker;
    victim->combatFlags &= ~0x80000000;
    victim->lighting.unknown68 = 0.0f;
    victim->lighting.unknown6c = 0.0f;
    setActorBehavior(victim, 6);
    victim->stateFlags |= 0x80000;
    clearActorEffect(victim);
    victim->updateAction = attacker->type->actions[action];
    victim->action = action;
    victim->phase = 0;
    victim->phaseFrame = 0;
    return 1;
}

void healAttacker(Actor *attacker, float amount)
{
    if (attacker && (playerActors[0] == attacker || playerActors[1] == attacker)) {
        if (attacker->attachment->id != 4 && attacker->attachment->id != 6)
            return;
        if (amount < 20.0f && attacker->attachment->id == 6)
            amount *= 0.625f;
        if ((attacker->stateFlags & 0x80) || attacker->health < 1.0f)
            return;

        amount += randomUnit() * 4.0f - 2.0f;
        attacker->previousHealth = healthAfterChange[attacker->playerIndex];
        healthAfterChange[attacker->playerIndex] += amount;
        if (healthAfterChange[attacker->playerIndex] > 100.0f)
            healthAfterChange[attacker->playerIndex] = 100.0f;
        attacker->health = healthAfterChange[attacker->playerIndex];
        healthBeforeChange[attacker->playerIndex] = healthAfterChange[attacker->playerIndex];
    }
}

Actor *tryStealthAttack(Actor *actor, Actor **targets, int count)
{
    int kind, dual = 0;
    int i;
    Actor *body, *enemy;
    StealthEffect *effect;

    for (i = 0; i < count; ++i) {
        body = targets[i];
        if (!body)
            continue;
        if (!((body->category >= 1000 && body->category < 5100) ||
              (body->category >= 1 && body->category <= 4)))
            continue;
        if (body->health < 1.0f)
            continue;
        enemy = body;
        if (enemy->stateFlags & 0x44882c0)
            continue;
        if (body->category >= 3000 && body->category < 5100 &&
            actor->attachment->id != 4 && actor->attachment->id != 6)
            continue;

        kind = classifyStealthAttack(body, actor);
        actor->flags &= ~64;
        switch (kind) {
        default:
            break;
        case FromBehind:
        case FromLeft:
        case FromRight:
        case FromFront:
        case FromAbove:
        case AcrossStep:
            body->shotSubject = body;
            body->shotTarget = actor;
            actor->shotSubject = body;
            actor->shotTarget = actor;
            actor->stealthPartner = body;
            actor->stateFlags |= 64;
            blendModelChannel(&actor->lighting, 2, 0, 1.0f);
            blendModelChannel(&actor->lighting, 3, 0, 1.0f);
            actor->flags &= ~64;
            actor->changeFlags &= ~32;

            prepareStealthVictim(body, stealthReactions[kind - 1], actor);
            blendModelChannel(&body->lighting, 2, 0, 1.0f);
            blendModelChannel(&body->lighting, 3, 0, 1.0f);
            body->flags &= ~64;
            body->changeFlags &= ~32;
            dual = tryJointKill(actor, body);
            if (!dual) {
                setActorAction(actor, stealthAttacks[kind - 1]);
                actor->flags &= ~0x100000;
                actor->flags |= 0xa0;
                pairActors(actor->shotTarget, actor->shotSubject);
                effect = (StealthEffect *)createTask(updateStealthEffect, 20000, sizeof(StealthEffect), "ST_BL");
                if (effect) {
                    blockActorEvents();
                    effect->phase = 0;
                    effect->attacker = actor;
                    effect->victim = body;
                    effect->action = actor->action;
                    switch (kind) {
                    default:         effect->gauge = 6; break;
                    case FromLeft:   effect->gauge = 4; break;
                    case FromRight:  effect->gauge = 4; break;
                    case FromFront:  effect->gauge = 4; break;
                    case FromAbove:  effect->gauge = 4; break;
                    case AcrossStep: effect->gauge = 4; break;
                    }
                    timerFlags |= 1;
                }
            }
            return body;
        }
    }
    return 0;
}

void destroyOnStageEnd(void *task)
{
    if (stageSignals & EndStage)
        destroyTask((Task *)task);
}

void updateStealthEffect(void *task)
{
    StealthEffect *monitor = (StealthEffect *)task;
    int exitMode;
    if (stageSignals & EndStage) {
        setEnvironment(currentStage);
        monitor->phase = 100;
    }
    switch (monitor->phase) {
    case 0:
        if (!(gameFlags & SplitScreen)) {
            monitor->blend = 96;
            setFrameBlend(1, monitor->blend);
        }
        monitor->alternate = destroyOnStageEnd;
        monitor->healed = 0;
        ++monitor->phase;
        monitor->initialHealth = monitor->attacker->health;
        break;
    case 1:
        if (monitor->attacker->health > monitor->initialHealth)
            monitor->healed = 1;
        exitMode = 0;
        if (monitor->action != monitor->attacker->action && !(monitor->victim->changeFlags & 32)) {
            if (monitor->victim->action != 24) {
                copyVector(&monitor->victim->lighting.position, &monitor->victim->stagePosition);
                playActorAnimation(monitor->victim, 216, 0);
                setActorAction(monitor->victim, 24);
            }
            monitor->delay = 2;
            exitMode = 2;
            blendModelChannel(&monitor->victim->lighting, 2, 0, 1.0f);
        } else if (!(monitor->attacker->stateFlags & 64)) {
            if (!monitor->healed)
                healAttacker(monitor->attacker, 40.0f);
            monitor->delay = 0;
            exitMode = 1;
            blendModelChannel(&monitor->victim->lighting, 2, 0, 1.0f);
        }
        if (!exitMode)
            break;
        ++monitor->phase;
        // Fall through.
    case 2:
        setEnvironment(currentStage);
        allowActorEvents();
        addStealthGauge(monitor->gauge, monitor->attacker->playerIndex);
        ++monitor->phase;
        // Fall through.
    case 3:
        --monitor->delay;
        if (monitor->delay > 0) {
            drawScreenQuad(0xffffff, 0x40808080, 1, 1);
            break;
        }
        // Fall through.
    case 100:
        timerFlags &= ~1;
        destroyTask((Task *)task);
        break;
    }
}

void unpairActors(Actor *actor)
{
    if (actor->partner) {
        actor->partner->partner = 0;
        actor->partner = 0;
    }
}

void pairActors(Actor *attacker, Actor *victim)
{
    unpairActors(attacker);
    attacker->partner = victim;
    attacker->pairedAction = attacker->action;
    attacker->shotTarget = attacker;
    attacker->shotSubject = victim;
    attacker->changeFlags |= 16;
    victim->partner = attacker;
    victim->pairedAction = victim->action;
    victim->shotTarget = attacker;
    victim->shotSubject = victim;
    victim->changeFlags |= 16;
}
