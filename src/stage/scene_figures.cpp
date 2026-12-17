#include "blood_effects.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_scenery.h"

DATA_SECTION Vec4 stage3Body[] = {
    {15234, -505, -4700, 3.128275f}
};

DATA_SECTION Vec4 stage4Bodies[] = {
    {11700, -3573, -6770, -2.775873f},
    {11150, -3560, -7400, 1.723078f}
};

DATA_SECTION PropPlacement stage4Mask[] = {
    {165104, {11200, -3555, -7347, 1}}
};

DATA_SECTION Vec4 stage5Body[] = {
    {5642, -1210, -3847, 1}
};

// Height pairs for the platform, Kiku, the left gate and the right gate.
DATA_SECTION Vec4 kikuScenePositions[] = {
    {4110, -6088, -900, 1},
    {4110, -6400, -900, 1},
    {3960.637f, -6430.356f, -899.2231f, 1},
    {3960.637f, -6750.356f, -899.2231f, 1},
    {3958, -6067.5f, -757, 1},
    {3958, -6419.5f, -757, 1},
    {3958, -6067.5f, -1042, 1},
    {3958, -6419.5f, -1042, 1}
};

void updateStage3Npc(void *task)
{
    LargeSceneryTask *current = (LargeSceneryTask *)task;
    Vec4 location, dir;
    if (stageSignals & EndStage) {
        current->phase = 0;
        current->update = releaseScenery;
        current->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (!stageEventIndex)
        return;
    if (!areaIsActive(&current->model.position, 0))
        return;
    if (!current->phase) {
        location.x = stage3Body[0].x;
        location.y = stage3Body[0].y - 5;
        location.z = stage3Body[0].z;
        location.w = 1;
        dir.x = 0;
        dir.y = -1;
        dir.z = 0;
        dir.w = 0;
        addBloodMark(&location, &dir, 0, 3);
        ++current->phase;
    }
    advanceModelAnimation(&current->model);
    drawActorModel(&current->model, 2);
}

void createStage3Npc()
{
    LargeSceneryTask *current = (LargeSceneryTask *)createTask(updateStage3Npc, 7000, sizeof(LargeSceneryTask), "NPC08");
    if (current) {
        current->phase = 0;
        loadActorModel(&current->model, 24, 0);
        initModelAnimation(&current->model, 84, 54);
        copyVector(&current->model.position, &stage3Body[0]);
        current->model.position.w = 1;
        current->model.rotation.y = stage3Body[0].w;
        current->model.motionFlags = 1;
        playModelChannel(&current->model, 0, 2, 0);
        playModelChannel(&current->model, 1, 5, 0);
        current->alternate = updateStage3Npc;
        current->group = 17;
    }
}

void updateStage4Body(void *task)
{
    LargeSceneryTask *current = (LargeSceneryTask *)task;
    if (stageSignals & EndStage) {
        current->phase = 0;
        current->update = releaseScenery;
        current->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    if (stageEventIndex != 2)
        return;
    if (!areaIsActive(&current->model.position, 0))
        return;
    advanceModelAnimation(&current->model);
    drawActorModel(&current->model, 2);
}

void createStage4Body(const Vec4 *position, int model, int pose, int channel)
{
    LargeSceneryTask *current = (LargeSceneryTask *)createTask(updateStage4Body, 7000, sizeof(LargeSceneryTask), "DBDY");
    if (current) {
        current->phase = 0;
        loadActorModel(&current->model, model, 0);
        if (!pose)
            initModelAnimation(&current->model, 84, 54);
        else
            initModelAnimation(&current->model, 84, 53);
        copyVector(&current->model.position, position);
        current->model.position.w = 1;
        current->model.rotation.y = position->w;
        current->model.motionFlags = 1;
        blendModelChannel(&current->model, 0, channel, 0);
        current->alternate = updateStage4Body;
        current->group = 17;
    }
}

void updateStage4Mask(void *task)
{
    StagePropTask *mask = (StagePropTask *)task;
    if (stageSignals & EndStage) {
        mask->phase = 0;
        mask->update = releaseStageProp;
        mask->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    if (!(activeAreaMask & mask->option))
        return;
    if (stageEventIndex != 2)
        return;
    advanceModelAnimation(&mask->model);
    updateModelBounds(&mask->model);
    drawModel(&mask->model, 2);
}

void createStage4Mask()
{
    StagePropTask *mask = (StagePropTask *)createTask(updateStage4Mask, 7000, sizeof(StagePropTask), "MASK");
    if (mask) {
        mask->phase = 0;
        mask->option = 0x1000;
        initLegacyItem(&mask->model, (const int *)(stageEffectData + stage4Mask[0].offset), 0, 326, 1);
        copyVector(&mask->model.position, &stage4Mask[0].position);
        mask->model.rotation.x = wrapAngle(4.712389f);
        mask->alternate = updateStage4Mask;
        mask->group = 17;
        mask->played = 0;
    }
}

void createStage4Bodies()
{
    createStage4Body(&stage4Bodies[0], 3, 0, 1);
    createStage4Body(&stage4Bodies[1], 16, 0, 0);
    createStage4Mask();
}

void updateStage5Npc(void *task)
{
    LargeSceneryTask *current = (LargeSceneryTask *)task;
    if (stageSignals & EndStage) {
        current->phase = 0;
        current->update = releaseScenery;
        current->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    if (!stageEventIndex)
        return;
    advanceModelAnimation(&current->model);
    drawActorModel(&current->model, 2);
}

void createStage5Npc()
{
    LargeSceneryTask *current = (LargeSceneryTask *)createTask(updateStage5Npc, 7000, sizeof(LargeSceneryTask), "NPC08");
    if (current) {
        current->phase = 0;
        loadActorModel(&current->model, 72, 0);
        initModelAnimation(&current->model, 84, 53);
        copyVector(&current->model.position, &stage5Body[0]);
        current->model.motionFlags = 1;
        playModelChannel(&current->model, 0, 2, 0);
        playModelChannel(&current->model, 1, 5, 0);
        current->alternate = updateStage5Npc;
        current->group = 17;
    }
}

void drawKiku(void *task)
{
    LargeSceneryTask *actor = (LargeSceneryTask *)task;
    if (!stageEventIndex)
        return;
    if (getGameMode() == InCutscene)
        return;
    drawActorModel(&actor->model, 2);
}

void updateKiku(void *task)
{
    LargeSceneryTask *actor = (LargeSceneryTask *)task;
    if (stageSignals & EndStage) {
        actor->phase = 0;
        actor->update = releaseScenery;
        actor->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (getGameMode() == InCutscene)
        return;
    if ((stageEventIndex == 1 && !(missionFlags & 1)) || (missionFlags & 2))
        actor->model.position.y = kikuScenePositions[3].y;
    else
        actor->model.position.y = kikuScenePositions[2].y;
    advanceModelAnimation(&actor->model);
    drawActorModel(&actor->model, 2);
}

void updateKikuScenery(void *task)
{
    StagePropGroup *items = (StagePropGroup *)task;
    if (stageSignals & EndStage) {
        items->phase = 0;
        items->update = releasePropGroup;
        items->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    if (missionFlags & 1)
        return;
    if (stageLayout == 1) {
        items->models[0].position.y = kikuScenePositions[1].y;
        items->models[1].position.y = kikuScenePositions[5].y;
        items->models[2].position.y = kikuScenePositions[7].y;
        items->models[1].rotation.y = 0;
        items->models[2].rotation.y = 0;
    } else if ((stageEventIndex == 1 && !(missionFlags & 1)) || (missionFlags & 2)) {
        items->models[0].position.y = kikuScenePositions[1].y;
        items->models[1].position.y = kikuScenePositions[5].y;
        items->models[2].position.y = kikuScenePositions[7].y;
        items->models[1].rotation.y = 0;
        items->models[2].rotation.y = 0;
    } else {
        items->models[0].position.y = kikuScenePositions[0].y;
        items->models[1].position.y = kikuScenePositions[4].y;
        items->models[2].position.y = kikuScenePositions[6].y;
        items->models[1].rotation.y = 0;
        items->models[2].rotation.y = 0;
    }
    for (items->index = 0; items->index < items->count; ++items->index) {
        advanceModelAnimation(&items->models[items->index]);
        updateModelBounds(&items->models[items->index]);
        drawModel(&items->models[items->index], 2);
    }
}

void createStage7Actors()
{
    LargeSceneryTask *actor;
    StagePropGroup *items;
    if (stageLayout != 1) {
        actor = (LargeSceneryTask *)createTask(updateKiku, 7000, sizeof(LargeSceneryTask), "KIKU");
        actor->alternate = drawKiku;
        loadActorModel(&actor->model, 66, 0);
        copyVector(&actor->model.position, &kikuScenePositions[1]);
        actor->model.rotation.y = wrapAngle(1.5707964f);
        initModelAnimation(&actor->model, 66, 2);
        actor->alternate = drawKiku;
        actor->group = 17;
    }
    items = (StagePropGroup *)createTask(updateKikuScenery, 7000, sizeof(StagePropGroup), "MOB1");
    initLegacyItem(&items->models[0], (const int *)(stageObjectData + 0x153b0), 0, 424, 1);
    copyVector(&items->models[0].position, &kikuScenePositions[0]);
    initLegacyItem(&items->models[1], (const int *)(stageObjectData + 0xacdb0), 0, 421, 1);
    copyVector(&items->models[1].position, &kikuScenePositions[4]);
    initLegacyItem(&items->models[2], (const int *)(stageObjectData + 0xb0e60), 0, 420, 1);
    copyVector(&items->models[2].position, &kikuScenePositions[6]);
    items->count = 3;
    items->alternate = updateKikuScenery;
    items->group = 17;
}
