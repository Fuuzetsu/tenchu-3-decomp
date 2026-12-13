#include "model_motion.h"
#include "model_draw.h"
#include "rikimaru_scene.h"
#include "texture_cache.h"

void updateRikimaruBackdrop(void *data)
{
    RikimaruBackdrop *bg = (RikimaruBackdrop *)data;
    switch (bg->step) {
    case 0:
        textureCache.loadGroup("gameover1.con", -1);
        initLegacyItem(&bg->model, (const int *)bg->geometry, 0, 489, 1);
        bg->model.rotation.x = 0;
        bg->model.rotation.y = 0;
        bg->model.rotation.z = 0;
        bg->model.rotation.w = 0;
        bg->model.position.x = 0;
        bg->model.position.y = 0;
        bg->model.position.z = 0;
        bg->model.position.w = 1;
        initBaseMotion(&bg->model, 0);
        ++bg->step;
        break;
    case 1:
        bg->alternate = redrawRikimaruBackdrop;
        ++bg->step;
        break;
    case 2:
        if (bg->scene->finished) {
            bg->update = closeRikimaruBackdrop;
            bg->step = 0;
            break;
        }
        advanceModelAnimation(&bg->model);
        updateModelBounds(&bg->model);
        drawModel(&bg->model, 0);
        break;
    }
}

void closeRikimaruBackdrop(void *data)
{
    RikimaruBackdrop *bg = (RikimaruBackdrop *)data;
    switch (bg->step) {
    case 0:
        textureCache.releaseGroup("gameover_riki_E.con");
        ++bg->step;
        break;
    case 1:
        textureCache.releaseGroup("gameover1_E.con");
        releaseLegacyModel(&bg->model);
        destroyTask(bg);
        break;
    }
}

void redrawRikimaruBackdrop(void *data)
{
    RikimaruBackdrop *bg = (RikimaruBackdrop *)data;
    drawModel(&bg->model, 0);
}
