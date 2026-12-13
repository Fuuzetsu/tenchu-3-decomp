#include "area_loading.h"
#include "fade.h"
#include "game_over.h"
#include "game_state.h"
#include "model_motion.h"
#include "resource.h"
#include "result_task.h"
#include "stage_layers.h"
#include "tesshu_scene.h"
#include "texture_cache.h"

extern void *graphicsDevice;

Task *startTesshuScene(int *result)
{
    TesshuScene *scene = (TesshuScene *)createTask(loadTesshuScene, 16, sizeof(TesshuScene), "Over3");
    scene->step = 0;
    scene->result = result;
    return scene;
}

void loadTesshuScene(void *data)
{
    TesshuScene *current = (TesshuScene *)data;
    unsigned bytes;
    int i;
    PoolAddress temp;
    Crow *task;
    Feather *feathers;
    switch (current->step) {
    case 0:
        bytes = tesshuFiles[gameLanguage].size;
        resourcePool.allocate((PoolAddress *)&current->archive, bytes);
        current->loaded = 0;
        startFileRead(tesshuFiles[gameLanguage].path, current->archive, bytes, &current->loaded);
        ++current->step;
    case 1:
        if (current->loaded) {
            current->camera = unpackEntry(current->archive, &tesshuAssets[gameLanguage][0]);
            current->frames = *(int *)current->camera;
            current->eyes = (Vec4 *)current->camera + 1;
            current->targets = (Vec4 *)current->camera + 1 + current->frames;
            current->page = (void *)(long)loadResultTexture(current->archive, &tesshuAssets[gameLanguage][1], 0);
            uploadResultPage(current->page, 0);
            current->motion = unpackEntry(current->archive, &tesshuAssets[gameLanguage][2]);
            markMotionBank(current->motion);
            prepareResource(0);
            temp = unpackEntry(current->archive, &tesshuAssets[gameLanguage][8]);
            uploadResultPage(temp, 10);
            selectStageLayers(28);
            resourcePool.release(&temp);
            current->finished = 0;
            showGameOverMessage(Tesshu, 400, &current->finished);
            for (i = 2; i <= 6; ++i) {
                task = (Crow *)createTask(updateCrow, 32, sizeof(Crow), "Crow");
                task->scene = current;
                task->step = 0;
                task->track = i;
            }
            feathers = (Feather *)createTask(updateFeather, 32, sizeof(Feather), "Feath");
            feathers->scene = current;
            feathers->step = 0;
            feathers->positions = (Vec4 *)(current->camera + 16 + current->frames * sizeof(Vec4) * 2);
            feathers->mesh = unpackEntry(current->archive, &tesshuAssets[gameLanguage][3]);
            feathers->texture = unpackEntry(current->archive, &tesshuAssets[gameLanguage][4]);
            resourcePool.release((PoolAddress *)&current->archive);
            primaryCamera->focalLength = 800;
            ++current->step;
        }
        areaMeshes[0].setName("stg_model\\gameover3\\");
        areaMeshes[0].close();
        break;
    case 2:
        if (areaMeshes[0].open(graphicsDevice, "stg_model\\gameover3\\gameover3.bgm"))
            ++current->step;
        break;
    case 3:
        initStageDraw(&current->background, &areaMeshes[0], 0);
        areaMeshes[1].setName("stg_model\\gameover3\\");
        areaMeshes[1].close();
        ++current->step;
        break;
    case 4:
        if (areaMeshes[1].open(graphicsDevice, "stg_model\\gameover3\\susuki.bgm"))
            ++current->step;
        break;
    case 5:
        initStageDraw(&current->grass, &areaMeshes[1], 0);
        ++current->step;
        break;
    case 6:
        if (textureCache.loadGroup("gameover_tetu_E.con", 0x200000))
            ++current->step;
        break;
    case 7:
        gameFlags &= ~0x1800000;
        startFade(15, FromBlack);
        current->choice = 0;
        current->step = 0;
        current->update = updateTesshuScene;
        current->lightFrame = 0;
        break;
    }
}
