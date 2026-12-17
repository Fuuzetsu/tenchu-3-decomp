#include "body_list.h"
#include "controller.h"
#include "enemy.h"
#include "model.h"
#include "save.h"

extern "C" void *memset(void *dest, int value, unsigned size);

#define PLACEMENT layout[actor->actorIndex]
#define SELECT_UPDATES()                                     \
    if (onlineSessionActive() && !isSessionHost()) {         \
        actor->update = runRemoteEnemy;                      \
        actor->alternate = drawRemoteEnemy;                  \
    } else {                                                 \
        actor->update = runEnemy;                            \
        actor->alternate = drawEnemy;                        \
    }

void updateEnemy(void *task)
{
    Actor *actor = (Actor *)task;
    ActorAnimation *anim = 0;
    EnemyPlacement *layout = 0;
    int slot, difficulty;
    unsigned short item;
    layout = stageEnemyPlacements();
    switch (actor->phase) {
    case 0:
        if (layout) {
            if (!PLACEMENT.id) {
                stageActors.actors[actor->actorIndex] = 0;
                --stageActors.activeEnemies;
                destroyTask(actor);
                break;
            }
            actor->combatFlags = 0;
            actor->type = actorTypes[PLACEMENT.type];
            switch (gameSave.data.difficulty) {
            case 0: difficulty = 1; break;
            case 1: difficulty = 2; break;
            case 2: difficulty = 4;
            }
            if (!(PLACEMENT.difficultyMask & difficulty)) {
                stageActors.actors[actor->actorIndex] = 0;
                --stageActors.activeEnemies;
                destroyTask(actor);
                break;
            }
            actor->animations = actor->type->animations;
            actor->actionBlends = actor->type->actionBlends;
            actor->enemyId = PLACEMENT.id;
            actor->enemyVariant = PLACEMENT.variant;
            actor->enemyMode = PLACEMENT.mode;
            actor->viewHeading = wrapAngle(PLACEMENT.heading * 0.017453292f);
            actor->scriptIndex = 0;
            actor->homeRadiusSquared = PLACEMENT.radius * PLACEMENT.radius;
            setOrigin(&actor->homePosition);
            actor->homePosition.x = PLACEMENT.homeX * 10.0f;
            actor->homePosition.z = PLACEMENT.homeZ * 10.0f;
            actor->homePosition.y = PLACEMENT.position.y;
            copyVector(&actor->stagePosition, &PLACEMENT.position);
            actor->stagePosition.w = 1.0f;
            copyVector(&actor->anchorA, &actor->stagePosition);
            copyVector(&actor->anchorB, &actor->stagePosition);
#define INITIAL_PLACEMENT
#include "enemy_setup.inl"
            actor->normalUpdate = runEnemy;
            actor->normalAlternate = drawEnemy;
        }
        ++actor->phase;
    case 1:
        if (enemyShutdown) {
            stageActors.actors[actor->actorIndex] = 0;
            --stageActors.activeEnemies;
            destroyTask(actor);
            break;
        }
        if (!modelReady(actor->type->appearance))
            break;
        if (!loadActorModel(&actor->lighting, actor->type->appearance, 0))
            break;
        ++actor->phase;
    case 2:
        zeroVector(&actor->previousPosition);
        zeroVector(&actor->movement);
        zeroVector(&actor->landingPosition);
        zeroVector(&actor->routeTarget);
        zeroVector(&actor->contactNormal);
        actor->enemyTarget = 0;
        actor->attachment = 0;
        actor->lockTarget = 0;
        actor->shotSubject = 0;
        actor->shotTarget = 0;
        actor->lastAttacker = 0;
        actor->sharedAnimations = 0;
        actor->partner = 0;
        actor->interactionItem = 0;
        actor->strengthAura = 0;
        actor->damageSource = 0;
        actor->damageCategory = -1;
        actor->grabGrace = 0;
        actor->effectPhase = 0;
        actor->damageGrace = 0;
        actor->flameHits = 0;
        actor->effectSource = 0;
        actor->requests = 0;
        actor->inputHistory.matches = 0;
        actor->queuedInput = 0;
        actor->buttons = 0;
        actor->recentButtons = 0;
        actor->pressedButtons = 0;
        actor->behaviorInput = 0;
        actor->statusFlags = 0;
        actor->stateFlags = 0;
        actor->changeFlags = 0;
        actor->cameraMode = 0;
        actor->viewType = 0;
        actor->enemyDelay = 0;
        actor->unknown536 = 0;
        actor->recoveryFrames = 0;
        actor->blockedFrames = 0;
        actor->unusedCountdown = 0;
        actor->lostTargetFrames = 0;
        actor->alertHistory = 0;
        actor->alertState = 0;
        actor->noticedFallen = 0;
        actor->removeRequested = 0;
        actor->stickSpeed = 0;
        actor->buttonBDelay = 0;
        actor->buttonBWindow = 0;
        actor->guardTime = actor->type->guardDuration * 8;
        actor->guardFrame = 0;
        actor->alertRange = 800.0f;
        actor->commandIndex = 0;
        actor->commandTime = 0;
        actor->scriptFlags = 0;
        actor->unknown52e = 0;
        actor->unknown52c = 0;
        actor->emergencyItemChosen = 0;
        actor->commandCounter = 0;
        actor->buttonBDelay = 0;
        actor->buttonBWindow = 0;
        actor->enrageTime = 0;
        actor->foot = 0;
        actor->hoverGround = 0.0f;
        actor->unknown524 = 0.0f;
        actor->hoverOffset = 100.0f;
        actor->ateBait = 0;
        actor->knockdownTime = -1;
        actor->areaLayer = 0;
        actor->stageResponse = 0;
        actor->flags9c = 0;
        actor->puppetTimer = 0;
        actor->effectFlags = 0;
        actor->ceilingHeight = 0.0f;
        clearCollectedFunds(actor);
        playModelChannel(&actor->lighting, 0, 0, 1);
        playModelChannel(&actor->lighting, 1, 2, 1);
        ++actor->phase;
        break;
    case 3:
        ++actor->phase;
    case 4:
        actor->lighting.nearest[0] = 0;
        actor->lighting.nearest[1] = 3;
        actor->lighting.nearest[2] = 1;
        actor->lighting.nearest[3] = 2;
        actor->lighting.viewDetail[1] = 1;
        actor->lighting.viewDetail[0] = 1;
        actor->playerIndex = 2;
        actor->impactDuration = actor->type->impactDuration * 8;
        actor->impactTime = 0;
        measureLocalAnchor(actor);
        copyVector(&actor->lighting.position, &actor->stagePosition);
        copyVector(&actor->lighting.origin, &actor->stagePosition);
        actor->lighting.rotation.y = actor->viewHeading;
        actor->areaLayer = enemyAreaLayer(&actor->stagePosition, actor->areaLayer);
        actor->lighting.motionFlags |= 0x80;
        actor->behaviorFrame = 0;
        actor->behaviorPhase = 0;
        actor->enemyTarget = playerActors[0];
        actor->targetDistance = 10000000.0f;
        actor->playerDistance[0] = 10000000.0f;
        actor->playerDistance[1] = 10000000.0f;
        initBody(actor, &actor->lighting.position, &actor->lighting.rotation,
                 actor->type->radius, actor->type->height, actor->type->category);
        if (actor->lighting.modelId == 71)
            actor->flags9c = 1;
        registerActor(actor);
        actor->bodyType = 2;
        actor->shape = 0;
        actor->health = actor->maxHealth = actor->previousHealth = actor->type->health;
        slot = 0;
        do {
            actor->enemyEffects[slot] = 0;
        } while (++slot < 4);

        // Built-in stages skip the bank count check. Extra actors in
        // streamed stages may have no corresponding placement.
        if (currentStage >= 10 && currentStage < 29 && currentStage != 18)
            goto placed;
        if (!enemyBank.header)
            goto dynamic;
        if (layout && actor->actorIndex < enemyBank.header->placementCount) {
        placed:
            if (PLACEMENT.waitForMission) {
                actor->update = waitForMission;
                actor->alternate = waitForMission;
            } else {
                SELECT_UPDATES();
            }
        } else {
        dynamic:
            SELECT_UPDATES();
        }

        if (actor->lighting.modelId == 71)
            actor->enemyFlags |= 4;
        if (actor->lighting.modelId == 71 || (actor->category >= 9000 && actor->category <= 9200)) {
            actor->animation = 0;
            anim = actor->animations;
        } else {
            actor->animation = 12;
            anim = &actor->animations[12];
        }
        initModelAnimation(&actor->lighting, anim->bank, anim->offset);
        advanceModelAnimation(&actor->lighting);
        copyVector(&actor->lighting.position, &actor->stagePosition);
        copyVector(&actor->lighting.origin, &actor->stagePosition);
        if (actor->lighting.modelId != 71) {
            setActorAction(actor, 3);
            actor->behavior = 0;
            setActorBehavior(actor, 6);
        } else {
            setActorAction(actor, 0);
            actor->behavior = 0;
            setActorBehavior(actor, 6);
            actor->alertState = 8;
            actor->combatFlags |= 0x8000;
        }
        actor->preAction = idleActor;
        actor->postAction = idleActor;
        actor->releasePhase = 0;
        actor->phaseFrame = 0;
        actor->phase = 0;
        actor->lockPhase = 0;
        actor->retreatState = 0;
        actor->retreatFrame = 0;
        actor->attachment = createAttachment(actor->type->attachmentId, 5, &actor->lighting, actor);
        setAttachmentVisibility(&actor->lighting, 0, 0);
        actor->flags = ActorReady;
        if (actor->lighting.modelId == 69 || actor->lighting.modelId == 70)
            actor->lighting.textureSet = actor->actorIndex % 3;
        else
            actor->lighting.textureSet = actor->type->textureSet;
        startEnemyEffects(actor);
        actor->queuedInput = 0;
        actor->directions = 0;
        initActorInput(&actor->inputHistory, enemyPatterns);
        assignActorSerial(actor);
        actor->actorSerial = actor->serial;
        actor->areaGrace = 0;
        actor->surface = 0;
        switch (actor->type->character) {
        default:
            actor->combatFlags |= TrackTarget;
            break;
        case 10: case 61: case 63: case 67: case 68: case 69: case 70: case 79:
            break;
        case 60: case 76: case 77: case 78:
            actor->combatFlags |= Hovering;
        }
        if (actor->enemyMode)
            actor->group = 128;
    }
}
