#include "clear_event.h"
#include "lens_flare.h"
#include "linkage.h"
#include "mission_event.h"
#include "stage9_boss.h"
#include "stage_callbacks.h"
#include "view.h"

DATA_SECTION Vec4 stage9Flare = {1500, -1548, 0, 1};
DATA_SECTION Vec4 stage9SparkOrigin = {1500, -1548, -200, 1};

void createStage9BossEffect()
{
    Stage9BossEffect *current = (Stage9BossEffect *)createTask(
        updateStage9BossEffect, 20000, sizeof(Stage9BossEffect), "St09StageBoss");
    int i;
    current->alternate = drawStage9BossEffect;
    current->group = 17;
    current->center.x = 1500;
    current->center.y = -1035;
    current->center.z = -940;
    current->center.w = 1;
    current->innerAngle = 0;
    current->outerAngle = 0;
    current->color = 0xff;
    current->fading = 0;
    for (i = 0; i < 3; ++i)
        current->ringAge[i] = (unsigned char)(i * 40);
    current->footTimer = 0;
    current->spawnTimer = 0;
    for (i = 0; i < 20; ++i)
        current->active[i] = 0;
    createMayuSpark(&stage9SparkOrigin);
}

#define BOSS ((Stage9BossEffect *)data)

void updateStage9BossEffect(void *data)
{
    int i;
    float distance;
    Vec4 delta;
    if (stageSignals & EndStage) {
        destroyTask(BOSS);
        return;
    }
    if ((missionFlags & SceneRunning) || getStageSwapCount())
        return;
    BOSS->innerAngle = wrapAngle(BOSS->innerAngle + 0.0052359877f);
    BOSS->outerAngle = wrapAngle(BOSS->outerAngle + 0.0034906585f);
    if (!BOSS->fading) {
        if (BOSS->alpha < 94)
            BOSS->alpha += 2;
        else
            BOSS->fading = 1;
    } else {
        if (BOSS->alpha > 34)
            BOSS->alpha -= 2;
        else
            BOSS->fading = 0;
    }
    for (i = 0; i < 3; ++i) {
        ++BOSS->ringAge[i];
        if (BOSS->ringAge[i] > 120)
            BOSS->ringAge[i] = 0;
    }
    for (i = 0; i < 20; ++i) {
        if (BOSS->active[i]) {
            subtractPosition(&delta, &stage9Flare, &BOSS->position[i]);
            normalizeXYZ(&delta);
            offsetAlong(&BOSS->position[i], &BOSS->position[i], &delta, 60);
            distance = distanceXYZ(&stage9Flare, &BOSS->position[i]);
            if (distance < 50)
                BOSS->active[i] = 0;
        }
    }
    ++BOSS->spawnTimer;
    if (BOSS->spawnTimer > 2) {
        BOSS->spawnTimer = 0;
        for (i = 0; i < 20; ++i) {
            if (!BOSS->active[i]) {
                BOSS->active[i] = 1;
                subtractPosition(&delta, &primaryCamera->target, &primaryCamera->eye);
                normalizeXYZ(&delta);
                offsetAlong(&BOSS->position[i], &primaryCamera->eye, &delta, 200);
                BOSS->position[i].x += randomBelow(400) + -200.0f;
                BOSS->position[i].y += randomBelow(400) + -200.0f;
                BOSS->position[i].z += randomBelow(400) + -200.0f;
                BOSS->tile[i] = (unsigned char)randomBelow(4);
                break;
            }
        }
    }
    drawStage9BossEffect(BOSS);
    ++BOSS->footTimer;
    if (BOSS->footTimer > 6) {
        BOSS->footTimer = 0;
        if (playerActors[0]) {
            distance = distanceXZ(&BOSS->center, &playerActors[0]->stagePosition);
            if (distance < 500)
                createStage9Foot(&playerActors[0]->stagePosition, BOSS->center.y,
                                 &playerActors[0]->lighting, &BOSS->center, 0);
        }
        if (clearEvent && clearEvent->actor) {
            distance = distanceXZ(&BOSS->center, &clearEvent->actor->stagePosition);
            if (distance < 500)
                createStage9Foot(&clearEvent->actor->stagePosition, BOSS->center.y,
                                 &clearEvent->actor->lighting, &BOSS->center, 0);
        }
    }
}

void drawStage9BossEffect(void *data)
{
    float brightness;
    Vec4 forward, aim, turn;
    drawStage9Rings(BOSS);
    anglesBetween(&aim, &primaryCamera->eye, &stage9Flare);
    anglesBetween(&forward, &primaryCamera->eye, &primaryCamera->target);
    turnDistance(&turn.x, aim.x, forward.x);
    turnDistance(&turn.y, aim.y, forward.y);
    if (turn.y > turn.x)
        turn.x = turn.y;
    if (turn.x < 0.7853982f) {
        brightness = 1 - turn.x / 0.7853982f * 1;
        drawDirectionalEffect(7, brightness, &stage9Flare, 1);
    }
    drawStage9Mist(BOSS);
}
