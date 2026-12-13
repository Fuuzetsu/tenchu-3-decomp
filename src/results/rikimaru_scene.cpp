#include "audio.h"
#include "fade.h"
#include "game_over.h"
#include "input.h"
#include "linkage.h"
#include "message_window.h"
#include "resource.h"
#include "result_task.h"
#include "rikimaru_scene.h"
#include "texture_cache.h"

DATA_SECTION int rikimaruWindowReady = 0;
DATA_SECTION MessageWindow *rikimaruWindow = 0;

Task *startRikimaruScene(int *result)
{
    RikimaruScene *scene = (RikimaruScene *)createTask(updateRikimaruScene, 5, sizeof(RikimaruScene), "GamOvr");
    scene->step = 0;
    scene->finished = 0;
    scene->result = result;
    scene->unknown44 = 0;
    scene->extra = 0;
    scene->archive = 0;
    scene->texture = 0;
    scene->model = 0;
    return scene;
}

#define ALLOCATE_SCENE_FILE(index, member) \
    current->loaded = 0; \
    prepareResource(0); \
    current->path = rikimaruFiles[index].path; \
    current->bytes = (rikimaruFiles[index].size + 2047) & ~2047; \
    resourcePool.allocate((PoolAddress *)&current->member, current->bytes); \
    ++current->step

#define LOAD_SCENE_PAGE(index, mode) \
    current->pages[current->pageCount] = (void *)(long)loadResultTexture( \
        current->archive, &rikimaruAssets[gameLanguage][index], mode); \
    uploadResultPage(current->pages[current->pageCount++], 0)

void updateRikimaruScene(void *data)
{
    RikimaruScene *current = (RikimaruScene *)data;
    Camera *cam = primaryCamera;
    unsigned input = pressedButtons[0];
    int page;
    RikimaruBackdrop *bg;
    RikimaruCamera *shot;
    WindowLayout dialog;
    switch (current->step) {
    case 0:
        ALLOCATE_SCENE_FILE(0, model);
        for (page = 0; page < 16; ++page)
            current->pages[page] = 0;
        current->pageCount = 0;
        break;
    case 1:
        ++current->step;
        current->loaded = 1;
        break;
    case 2:
        if (current->loaded)
            ++current->step;
        break;
    case 3:
        ALLOCATE_SCENE_FILE(1, texture);
        break;
    case 4:
        ++current->step;
        current->loaded = 1;
        break;
    case 5:
        if (current->loaded)
            ++current->step;
        break;
    case 6:
        if (!textureCache.loadGroup("gameover_riki_E.con", 0x200000))
            break;
        ALLOCATE_SCENE_FILE(gameLanguage + 2, archive);
        break;
    case 7:
        if (readResourceFile(current->path, current->archive, current->bytes, &current->loaded) > 0)
            ++current->step;
        break;
    case 8:
        if (current->loaded)
            ++current->step;
        break;
    case 9:
        LOAD_SCENE_PAGE(0, 1);
        ++current->step;
        break;
    case 10:
        LOAD_SCENE_PAGE(1, 0);
        ++current->step;
        break;
    case 11:
        LOAD_SCENE_PAGE(2, 0);
        current->step = 20;
        break;
    case 20:
        shot = (RikimaruCamera *)createTask(moveRikimaruCamera, 128, sizeof(RikimaruCamera), "G1cam");
        shot->step = 0;
        shot->scene = current;
        shot->start.x = 12;
        shot->start.y = -90;
        shot->start.z = -136;
        shot->start.w = 1;
        shot->end.x = 12;
        shot->end.y = -333;
        shot->end.z = -806;
        shot->end.w = 1;
        shot->target.x = 12;
        shot->target.y = -83;
        shot->target.z = 0;
        shot->target.w = 1;
        copyVector(&primaryCamera->target, &shot->target);
        copyVector(&primaryCamera->eye, &shot->eye);
        shot->speed = 0.1f;
        createLeafVortex(&shot->target, &current->finished, 0);
        createLeafVortex(&shot->target, &current->finished, 1);
        createLeafVortex(&shot->target, &current->finished, 2);
        createLeafFall(&shot->target, &current->finished);
        bg = (RikimaruBackdrop *)createTask(updateRikimaruBackdrop, 16, sizeof(RikimaruBackdrop), "GovrBG");
        bg->step = 0;
        bg->scene = current;
        bg->geometry = current->model;
        bg->texture = current->texture;
        showGameOverMessage(Rikimaru, 200, &current->finished);
        current->unknown6c = 0;
        current->unknown70 = 0;
        cam->angles.y = 0;
        stageSignals &= ~EndStage;
        current->offset.x = 0;
        current->offset.y = 0;
        current->offset.z = 0;
        current->offset.w = 0;
        startSceneSmoke(&shot->start, &current->offset, &current->smoke, 0);
        gameFlags &= ~0x1800000;
        startFade(120, FromBlack);
        current->musicDelay = 60;
        current->step = 30;
        break;
    case 30:
        if (!current->musicDelay && playMusic(5))
            ++current->step;
        if (current->musicDelay)
            --current->musicDelay;
    case 31:
        if (input & cancelButton) {
            playChannelEffect(39, 1, MaxVolume, MaxVolume);
            current->choice = 1;
            dialog.type = 0;
            dialog.x = 48;
            dialog.y = 184;
            dialog.width = 544;
            dialog.height = 112;
            dialog.depth = 0x04ffffff;
            rikimaruWindowReady = 0;
            rikimaruWindow = openMessageWindow<ExitPrompt>(&dialog, &rikimaruWindowReady);
            current->step = 100;
            break;
        }
        if (input & Start) {
            playChannelEffect(39, 1, MaxVolume, MaxVolume);
            current->choice = 2;
            current->step = 40;
        }
        break;
    case 40:
        startFade(140, ToBlack);
        ++current->step;
        break;
    case 41:
        if (fadeComplete())
            current->step = 1000;
        break;
    case 100:
        if (rikimaruWindowReady)
            ++current->step;
        break;
    case 101:
        if (input & confirmButton) {
            playChannelEffect(39, 2, MaxVolume, MaxVolume);
            rikimaruWindowReady = 0;
            closeMessageWindow(rikimaruWindow);
            current->step = 103;
        } else if (input & cancelButton) {
            rikimaruWindowReady = 0;
            closeMessageWindow(rikimaruWindow);
            current->step = 102;
        }
        break;
    case 102:
        if (rikimaruWindowReady)
            current->step = 31;
        break;
    case 103:
        if (rikimaruWindowReady)
            current->step = 40;
        break;
    case 1000:
        current->finished = 1;
        stageSignals |= EndStage;
        ++current->step;
        break;
    case 1001:
        ++current->step;
        break;
    case 1002:
        if (current->extra)
            resourcePool.release(&current->extra);
        if (current->model)
            resourcePool.release((PoolAddress *)&current->model);
        if (current->texture)
            resourcePool.release((PoolAddress *)&current->texture);
        if (current->archive)
            resourcePool.release((PoolAddress *)&current->archive);
        for (page = 0; page < 16; ++page)
            if (current->pages[page])
                resourcePool.release(&current->pages[page]);
        ++current->step;
        break;
    case 1003:
        *current->result = current->choice;
        destroyTask(current);
        break;
    }
}
