#include "result_task.h"
#include "area_loading.h"
#include "environment.h"
#include "fade.h"
#include "model_motion.h"
#include "sky.h"
#include "stage_control.h"

extern void *graphicsDevice;

int monzenModels[3] = {2, 6, 9};

void closeMonzen(void *data);

void showMonzen(void *data)
{
    MonzenTask *monzen = (MonzenTask *)data;
    unsigned char showStage;
    unsigned short hero = missionStats[monzen->screen->player].character;
    if (*monzen->choice) {
        monzen->update = closeMonzen;
        return;
    }
    showStage = 1;
    switch (monzen->phase) {
    case 0:
        resetLights();
        loadStageLighting(34);
        setEnvironment(250);
        monzen->frames = *(int *)monzen->camera;
        monzen->eyes = (Vec4 *)monzen->camera + 1;
        monzen->targets = (Vec4 *)monzen->camera + 1 + monzen->frames;
        primaryCamera->focalLength = 800;
        ++monzen->phase;
    case 1:
        if (!loadActorModel(&monzen->actor, monzenModels[hero], 0))
            break;
        initExternalMotion(&monzen->actor, monzen->motion, hero + 2);
        monzen->actor.motionFlags |= 1;
        setModelLights(&monzen->actor, 1, 2, 3, 0, 0);
        areaMeshes[0].setName("stg_model\\monzenbarai\\");
        areaMeshes[0].close();
        ++monzen->phase;
    case 2:
        if (areaMeshes[0].open(graphicsDevice, "stg_model\\monzenbarai\\monzen.bgm"))
            ++monzen->phase;
        return;
    case 3:
        initStageDraw(&monzen->stage, areaMeshes, 0);
        initLegacyItem(&monzen->leftDoor, (const int *)monzen->doors, 0, 487, 1);
        attachModel(&monzen->leftDoor, &monzen->actor, 5, 0);
        initBaseMotion(&monzen->leftDoor, 0);
        setModelLights(&monzen->leftDoor, 1, 2, 3, 0, 0);
        initLegacyItem(&monzen->rightDoor, (const int *)(monzen->doors + 0x77e0), 0, 488, 1);
        attachModel(&monzen->rightDoor, &monzen->actor, 7, 0);
        initBaseMotion(&monzen->rightDoor, 0);
        setModelLights(&monzen->rightDoor, 1, 2, 3, 0, 0);
        startSkyPreset(0);
        monzen->screen->ready = 1;
        monzen->phase = 100;
        return;

    case 100:
        monzen->phase = 4;
        showStage = 0;
    case 4:
        if (monzen->screen->skip) {
            // The final samples of both 240-frame camera tracks.
            primaryCamera->eye.x = 244.99973f;
            primaryCamera->eye.y = 50.794762f;
            primaryCamera->eye.z = -722.23798f;
            primaryCamera->eye.w = 1.0f;
            primaryCamera->target.x = 50.957573f;
            primaryCamera->target.y = -331.05106f;
            primaryCamera->target.z = -162.213f;
            primaryCamera->target.w = 1.0f;
            startFade(10, FromWhite);
            ++monzen->phase;
            break;
        }
        copyVector(&primaryCamera->eye, monzen->eyes++);
        copyVector(&primaryCamera->target, monzen->targets++);
        if (--monzen->frames == 0)
            ++monzen->phase;
        break;
    }
    if (showStage) {
        resetAreaDraws();
        submitModelNode(&monzen->stage, 0);
    }
    advanceModelAnimation(&monzen->actor);
    drawActorModel(&monzen->actor, 2);
    advanceModelAnimation(&monzen->leftDoor);
    updateModelBounds(&monzen->leftDoor);
    drawModel(&monzen->leftDoor, 2);
    advanceModelAnimation(&monzen->rightDoor);
    updateModelBounds(&monzen->rightDoor);
    drawModel(&monzen->rightDoor, 2);
}

void closeMonzen(void *data)
{
    MonzenTask *monzen = (MonzenTask *)data;
    stopSky();
    areaMeshes[0].close();
    releaseLegacyModel(&monzen->rightDoor);
    releaseLegacyModel(&monzen->leftDoor);
    releaseActorModel(&monzen->actor);
    resourcePool.release((PoolAddress *)&monzen->textures);
    resourcePool.release((PoolAddress *)&monzen->doors);
    resourcePool.release((PoolAddress *)&monzen->scene);
    resourcePool.release((PoolAddress *)&monzen->motion);
    resourcePool.release((PoolAddress *)&monzen->camera);
    destroyTask(monzen);
}
