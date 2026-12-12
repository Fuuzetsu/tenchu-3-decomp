#include "skill_demo.h"
#include "audio.h"
#include "camera_control.h"
#include "character.h"
#include "clear_event.h"
#include "controller.h"
#include "environment.h"
#include "linkage.h"
#include "player_camera.h"
#include "scene_actor.h"

DATA_SECTION unsigned demoFlags = 0;
DATA_SECTION SkillDisplay *skillDisplay = 0;
// Each pair gives frame counts in 60 Hz and 50 Hz modes, respectively.
DATA_SECTION short demoFade[2] = {15, 15};
DATA_SECTION short demoHold[2] = {780, 650};
DATA_SECTION short demoDuration[2] = {1195, 1004};
DATA_SECTION short demoVoiceDelay[2] = {135, 112};

SkillDemo *startSkillDemo(short player)
{
    if (currentStage == 28)
        return 0;
    SkillDemo *demo = (SkillDemo *)createTask(updateSkillDemo, 0, sizeof(SkillDemo), "SSDemo");
    if (demo) {
        demo->group = 3;
        demo->player = player;
        demo->phase = 0;
        blockActorEvents();
        timerFlags |= 1;
        disableClearEvent();
        changeGameMode(SkillDemonstration);
    }
    return demo;
}

void updateSkillDemo(void *task)
{
    SkillDemo *sequence = (SkillDemo *)task;
    Actor *player = sequence->actor;
    short transition = demoHold[DEMO_RATE] + demoFade[DEMO_RATE];
    Vec4 origin;

    if ((pressedButtons[0] & Start) && sequence->phase > 1 && sequence->phase <= 4) {
        if (sequence->phase < 4) {
            sequence->phase = 4;
            if (skillDisplay)
                skillDisplay->reveal = 1;
            forceControllerCheck = 1;
        }
        if (sequence->remaining > transition) {
            sequence->remaining = transition;
        } else {
            playEffect(39, 0);
            sequence->remaining = 15;
        }
    }

    switch (sequence->phase) {
    case 0:
        copyVector(&origin, &playerActors[sequence->player]->stagePosition);
        origin.y -= 100000.0f;
        sequence->actor = createScenePlayer(sequence->player, &origin);
        if (!sequence->actor) {
            sequence->phase = 100;
            return;
        }
        setEnvironment(201);
        setGameplaySuspension(1);
        sequence->actor->group = 128;
        ++sequence->phase;
        return;
    case 1:
        if (!(player->flags & ActorReady))
            return;
        startCameraShot(0, 9, 0, &player->lighting.position, &player->lighting.position,
                        &player->lighting.rotation.y, &player->lighting.rotation.y,
                        &player->lighting.position);
        sequence->remaining = demoDuration[DEMO_RATE];
        createSkillDisplay(&player->lighting.position, &sequence->remaining);
        demoFlags |= 1;
        ++sequence->phase;
        // Fall through to start the animation as soon as the actor is ready.
    case 2:
        if (activateScenePlayer(player))
            ++sequence->phase;
        break;
    case 3:
        if (scenePlayerFinished(player)) {
            if (skillDisplay)
                skillDisplay->reveal = 1;
            forceControllerCheck = 1;
            ++sequence->phase;
        }
        if (sequence->remaining > transition)
            --sequence->remaining;
        break;
    case 4:
        if (sequence->remaining <= transition)
            zeroVector(&player->lighting.unknownA0);
        if (sequence->remaining <= transition)
            disableShotCollision(0);
        if (sequence->remaining && sequence->remaining != transition)
            --sequence->remaining;
        if (sequence->remaining >= 15)
            break;
        // Fall through to restore the normal player camera.
    case 5:
        sequence->remaining = 0;
        playerCameras[sequence->player]->mode = -1;
        setGameplaySuspension(0);
        allowActorEvents();
        removeScenePlayer(player);
        // Fall through. Phase 100 also handles failed actor creation.
    case 100:
        forceControllerCheck = 0;
        setEnvironment(currentStage);
        destroyTask(sequence);
        timerFlags &= ~1;
        enableClearEvent();
        changeGameMode(InMission);
        demoFlags &= ~1;
        return;
    }
    updatePlayerCamera(0, &player->lighting.position, player->lighting.rotation.y, 0);
}

void createSkillDisplay(const Vec4 *position, short *remaining)
{
    SkillDisplay *display = 0;
    if (skillDisplay)
        return;
    display = (SkillDisplay *)createTask(updateSkillDisplay, 1, sizeof(SkillDisplay), "SSDmn");
    if (display) {
        display->group = 3;
        copyVector(&display->position, position);
        display->reveal = 0;
        display->remaining = remaining;
        display->frame = *display->remaining;
        display->backdrop = createSkillBackdrop(display);
        display->fragments = createSkillFragments(display);
        display->flash = createSkillFlash(display);
        display->light = createSkillLight(display);
        display->disc = createSkillDisc(display);
        // The second ring replaces the saved pointer. Both tasks stay active.
        display->ring = createSkillRing(display, 0.01f);
        display->ring = createSkillRing(display, -0.01f);
        display->symbols = createSkillSymbols(display);
        display->sparks = createSkillSparks(display);
        display->particles = createSkillParticles(display);
        display->player = 0;
    }
    skillDisplay = display;
}

void updateSkillDisplay(void *task)
{
    SkillDisplay *demo = (SkillDisplay *)task;
    short cutoff = demoFade[DEMO_RATE] + demoHold[DEMO_RATE];
    if ((stageSignals & EndStage) || !demo->frame) {
        activeSkills[demo->player] |= currentSkill(demo->player);
        skillDisplay = 0;
        destroyTask((Task *)task);
        return;
    }
    if ((pressedButtons[0] & Start) && demo->frame > 15) {
        if (demo->frame > cutoff) {
            stopEffect(3172);
            stopEffect(3173);
            if (missionStats[0].character == Rikimaru)
                stopEffect(3174);
            else
                stopEffect(3877);
            demo->frame = cutoff;
        } else {
            demo->frame = 15;
        }
    }

    if (gameFlags & Timing50Hz) {
        if (demo->frame == demoDuration[1] - 1)
            playEffect(3172, 0);
        if (demo->frame == demoDuration[1] - demoVoiceDelay[1]) {
            if (missionStats[0].character == Rikimaru)
                playEffect(3174, 0);
            else
                playEffect(3877, 0);
        }
        if (demo->frame == demoHold[1] + demoFade[1] + 60)
            playEffect(3173, 0);
    } else {
        if (demo->frame == demoDuration[0] - 1)
            playEffect(3172, 0);
        if (demo->frame == demoDuration[0] - demoVoiceDelay[0]) {
            if (missionStats[0].character == Rikimaru)
                playEffect(3174, 0);
            else
                playEffect(3877, 0);
        }
        if (demo->frame == demoHold[0] + demoFade[0] + 50)
            playEffect(3173, 0);
    }
    if (demo->frame > 15)
        demo->frame = *demo->remaining;
    else if (demo->frame)
        --demo->frame;
}
