#include "player_load.h"
#include "attachment_dust.h"
#include "bees.h"
#include "body_list.h"
#include "camera_control.h"
#include "character.h"
#include "clear_event.h"
#include "enemy.h"
#include "model_effects.h"
#include "muramasa.h"
#include "pause.h"
#include "player_camera.h"
#include "player_frame.h"
#include "results.h"
#include "screen.h"
#include "session_packet.h"
#include "sinm.h"
#include "smoke.h"
#include "snowfall.h"
#include "stage_drips.h"
#include "stage_hazards.h"
#include "stage_items.h"
#include "stage_rain.h"
#include "stage_ripple.h"
#include "stage_snow.h"
#include "stage_traps.h"
#include "thunder.h"
#include "trap_hands.h"
#include "view.h"

extern "C" int sprintf(char *out, const char *format, ...);
extern "C" void *memcpy(void *dest, const void *source, unsigned size);
ClearEvent *createClearEvent();
void startPlayerInfo(int player);

void loadPlayer(void *task)
{
    Actor *player = (Actor *)task;
    // Even the disabled step message and its stack buffer survive in the retail build.
    int showPhase = 0;
    char stepText[104];
    float **directionList;
    int cameraType;
    if (0)
        sprintf(stepText, "step0=%d\n", player->phase);

    // Successful phases fall through. A pending model retries at phase 2.
    switch (player->phase) {
    case 0:
        requestCheckpoint();
        defeatSource = 0;
        player->flags = 0;
        player->surface = 0;
        player->pressedButtons = 0;
        player->recentButtons = 0;
        player->buttons = 0;
        player->stickSpeed = 0;
        player->stickHeading = 0;
        player->stickAxes.all = 0;
        playerLoadState[player->playerIndex] = 0;
        ++player->phase;
    case 1:
        player->statusFlags = 0;
        if (removePlayerItem(player->playerIndex, ItemCodeBase + 21))
            player->statusFlags |= 1;
        loadSkills(player->playerIndex);
        ++player->phase;
    case 2:
        if (!loadActorModel(&player->lighting, player->type->appearance, 0))
            return;
        ++player->phase;
    case 3:
        player->animation = 0;
        measureLocalAnchor(player);
        zeroVector(&player->lighting.rotation);
        if (!(gameFlags & SplitScreen)) {
            if (currentStage > 10) {
                if (currentStage == 29 || currentStage == 30) {
                    copyVector(&player->lighting.position,
                               &storyStarts[currentStage - 19][player->type->character]);
                } else if (currentStage == 26) {
                    if (player->type->character == Rikimaru)
                        copyVector(&player->lighting.position, &firstPlayerStarts[currentStage - 10]);
                    else
                        copyVector(&player->lighting.position, &firstPlayerStarts[currentStage - 9]);
                } else {
                    copyVector(&player->lighting.position, &firstPlayerStarts[currentStage - 10]);
                }
            } else {
                copyVector(&player->lighting.position,
                           &storyStarts[currentStage][player->type->character]);
            }
        } else {
            if (!player->playerIndex)
                copyVector(&player->lighting.position, &firstPlayerStarts[currentStage - 10]);
            else
                copyVector(&player->lighting.position, &secondPlayerStarts[currentStage - 10]);
        }
        player->lighting.rotation.y = player->lighting.position.w;
        player->lighting.position.w = 1;
        copyVector(&player->stagePosition, &player->lighting.position);
        copyVector(&player->anchorA, &player->lighting.position);
        copyVector(&player->anchorB, &player->lighting.position);
        copyVector(&player->previousPosition, &player->lighting.position);
        copyVector(&player->position, &player->lighting.position);
        zeroVector(&player->routeTarget);
        player->viewHeading = player->lighting.rotation.y;
        player->carryZ = 0;
        player->carryX = 0;
        ++player->phase;
    case 4:
        ++player->phase;
    case 5:
        player->lighting.viewDetail[1] = 1;
        player->lighting.viewDetail[0] = 1;
        ++player->phase;
    case 6:
        ++player->phase;
    case 7:
        player->attachment = createAttachment(player->type->attachmentId, 5, &player->lighting, player);
        setAttachmentVisibility(&player->lighting, 0, 0);
        ++player->phase;
    case 8:
        ++player->phase;
    case 9:
        ++player->phase;
    case 10:
        ++player->phase;
    case 11:
        ++player->phase;
    case 12:
        ++player->phase;
    case 13:
        ++player->phase;
    case 14:
        player->queuedInput = 0;
        player->directions = &playerDirections[player->playerIndex];
        switch (player->type->character) {
        default:
            directionList = alternateDirections;
            break;
        case 86: case 99: case 101:
            directionList = standardDirections;
        }
        initDirections(player->directions, directionList);
        player->flags = ActorReady;
        player->stateFlags = 0;
        player->strengthTime = 0;
        player->fadeTimer = 0;
        player->lockTarget = 0;
        player->original = 0;
        player->lockPhase = 0;
        player->strengthAura = 0;
        player->lastAttacker = 0;
        player->partner = 0;
        player->knockdownTime = -1;
        player->cameraMode = 0;
        player->interactionItem = 0;
        player->areaLayer = 0;
        player->buttonBDelay = 0;
        player->buttonBWindow = 0;
        player->guardTime = player->type->guardDuration * 8;
        player->guardFrame = 0;
        player->holdCameraHeading = 0;
        player->unknown54c = 0;
        player->stageResponse = 0;
        player->timer54e = 6000;
        player->effectFlags = 0;
        player->effectSource = 0;
        player->cord = 0;
        clearCollectedFunds(player);
        player->funds = 0;
        player->viewType = 0;
        player->foot = 0;
        player->changeFlags = 0;
        player->ceilingHeight = 0;
        player->grabGrace = 0;
        player->effectPhase = 0;
        player->damageSource = 0;
        player->damageCategory = -1;
        player->lighting.textureSet = player->type->textureSet;
        initBody(player, &player->stagePosition, &player->lighting.rotation,
                 player->type->radius, player->type->height, player->type->category);
        player->bodyType = 2;
        player->shape = 0;
        healthAfterChange[player->playerIndex] = 100;
        healthBeforeChange[player->playerIndex] = healthAfterChange[player->playerIndex];
        player->maxHealth = healthAfterChange[player->playerIndex];
        player->health = player->maxHealth;
        player->previousHealth = player->health;
        player->combatFlags = 0x8000;
        player->postAction = idleActor;
        player->preAction = player->postAction;
        player->damageGrace = 0;
        player->flameHits = 0;
        player->goldAura = 0;
        player->goldTime = 0;
        player->whiteButtonLatched = 0;
        player->usingCamouflage = 0;
        player->ukemiHeading = 0;
        ++player->phase;
        // The link check only guards fallthrough. A later call enters phase 15 directly.
        if (onlineEnabled && cableConnected) {
    case 15:
            if (player->flags & ActorActive) {
                if (onlineSessionActive() && !isSessionHost()) {
                    player->update = updateClientPlayer;
                    player->alternate = redrawClientPlayer;
                } else {
                    player->update = updateStagePlayer;
                    player->alternate = redrawStagePlayer;
                    setActorBehavior(player, 6);
                }
                if (player->type->character == Tesshu && currentStage == 2)
                    startTesshuStage2(player);
                else
                    setActorAction(player, 0);
                // This also resets the phase just set by the Tesshu stage 2 helper.
                player->phase = 0;
                registerPlayer(player, player->playerIndex);
                switch (player->type->character) {
                default:
                    cameraType = 0;
                    break;
                case Ayame:
                    cameraType = 1;
                    break;
                case Tesshu:
                    cameraType = 2;
                }
                createCameraController(player->playerIndex, &player->lighting.position,
                                       player->lighting.rotation.y, cameraType);
                setAttachmentVisibility(&player->lighting, 1, 0);
                startPlayerInfo(player->playerIndex);
                if (currentStage == 4 && player->type->character == Tesshu)
                    scatterLoadout(player->playerIndex);
                memcpy(&player->bag, &loadouts[player->playerIndex], sizeof(Loadout));
                player->bag.pickupTimer = 0;
                player->bag.pickupStatus = 0;
                if (carriedCount(ItemCodeBase + 45, &player->bag))
                    player->statusFlags |= 64;
                player->enrageTime = 0;
                switch (player->type->character) {
                default:
                    player->bag.equipped = ItemCodeBase + 34;
                    if (!(gameFlags & SplitScreen))
                        createMuramasa((EquipmentAttachment *)player->attachment);
                    break;
                case Ayame:
                    player->bag.equipped = ItemCodeBase + 37;
                    if (!(gameFlags & SplitScreen))
                        createMuramasa((EquipmentAttachment *)player->attachment);
                    break;
                case Tesshu:
                    player->bag.equipped = ItemCodeBase + 40;
                    createTimedAura(&player->lighting, &player->enrageTime);
                }
                missionStats[player->playerIndex].time = 0;
                missionStats[player->playerIndex].stealthKills = 0;
                missionStats[player->playerIndex].regularKills = 0;
                missionStats[player->playerIndex].innocentsKilled = 0;
                missionStats[player->playerIndex].timesSpotted = 0;
                missionStats[player->playerIndex].stealthGauge = 0;
                missionStats[player->playerIndex].displayedGauge = 0;
                missionStats[player->playerIndex].scoreBonuses = 0;
                missionStats[player->playerIndex].penaltyCount = 0;
                player->enemyGroup = 1;
                player->normalUpdate = updateStagePlayer;
                player->normalAlternate = redrawStagePlayer;
                if (!player->playerIndex) {
                    createClearEvent();
                    createDeathManager();
                }
                createNegative(player->playerIndex);
                player->shotTarget = player;
                player->shotSubject = player;
                player->cameraSlot = !player->playerIndex ? &primaryCamera : &secondaryCamera;
                player->stickCameraHeading = (*player->cameraSlot)->angles.y;
                player->lastStickHeading = 0;
                assignActorSerial(player);
                player->actorSerial = player->serial;
                playerCameras[player->playerIndex] = createPlayerCamera(player);
                player->impactDuration = player->type->impactDuration * 8;
                player->impactTime = 0;
                eventBlockers = 0;
                actorPauseCount = 0;
                playActorAnimation(player, player->animation, 0);
                if (!(gameFlags & SplitScreen)) {
                    switch (currentStage) {
                    case 0: case 16:
                        startPlayerStorm(player);
                        break;
                    case 1:
                        createBreath(&player->lighting, &player->health);
                        createRippleSource(&player->lighting);
                        startHotSpring();
                        startPlayerSnow(player);
                        break;
                    case 2:
                        if (player->type->character == Ayame)
                            createThunder(&player->lighting);
                        break;
                    case 3:
                        startStage3Hazards();
                        startStageHives();
                        break;
                    case 4:
                        startStageDrips((DripOrigin *)&player->stagePosition);
                        createRippleSource(&player->lighting);
                        createAttachmentSpray((EquipmentAttachment *)player->attachment, &player->flags, 1);
                        break;
                    case 6:
                        startStageHives();
                        break;
                    case 5:
                        if (player->type->character != Tesshu)
                            startHandTrap();
                    case 11:
                        createStageMist();
                        break;
                    case 7:
                        startStageTraps();
                        createStageMist();
                        break;
                    case 8: case 9:
                        startStageHaze();
                    case 30:
                        createRippleSource(&player->lighting);
                        createAttachmentSpray((EquipmentAttachment *)player->attachment, &player->flags, 1);
                    }
                } else {
                    startPlayerEffects(player);
                }
                createBubbles(&player->lighting, &player->health);
            }
        }
    }
}
