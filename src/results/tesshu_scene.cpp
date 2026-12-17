#include "audio.h"
#include "block_pool.h"
#include "fade.h"
#include "game_over.h"
#include "game_state.h"
#include "input.h"
#include "lens_flare.h"
#include "linkage.h"
#include "message_window.h"
#include "stage_control.h"
#include "tesshu_scene.h"
#include "texture_cache.h"

DATA_SECTION MessageWindow *tesshuWindow = 0;
DATA_SECTION int tesshuWindowReady = 0;

void updateTesshuScene(void *data)
{
    TesshuScene *work = (TesshuScene *)data;
    unsigned pressed = pressedButtons[0];
    WindowLayout layout;
    Vec4 source;
    float lightLevel;
    if (work->frames) {
        copyVector(&primaryCamera->eye, work->eyes++);
        copyVector(&primaryCamera->target, work->targets++);
        --work->frames;
    }
    source.x = -2390;
    source.y = -2274;
    source.z = 8600;
    source.w = 1;
    lightLevel = (float)work->lightFrame / 600 * 1.32f + 0.68f;
    if (work->lightFrame < 600)
        ++work->lightFrame;
    drawDirectionalEffect(1, lightLevel, &source, 1);

    switch (work->step) {
    case 0:
        if (fadeComplete() && playMusic(29))
            ++work->step;
    case 1:
        if (pressed & cancelButton) {
            layout.type = 0;
            layout.x = 48;
            layout.y = 184;
            layout.width = 544;
            layout.height = 112;
            layout.depth = 0x04ffffff;
            tesshuWindowReady = 0;
            tesshuWindow = openMessageWindow<ExitPrompt>(&layout, &tesshuWindowReady);
            work->step = 100;
            break;
        }
        if (pressed & Start)
            work->choice = 2;
        if (work->choice) {
            playChannelEffect(39, 1, MaxVolume, MaxVolume);
            startFade(140, ToBlack);
            work->step = 2;
        }
        break;
    case 2:
        if (fadeComplete())
            ++work->step;
        break;
    case 3:
        work->finished = 1;
        ++work->step;
        return;
    case 4:
        textureCache.releaseGroup("gameover_tetu_E.con");
        *work->result = work->choice;
        resourcePool.release((PoolAddress *)&work->unusedBuffers[1]);
        resourcePool.release((PoolAddress *)&work->unusedBuffers[0]);
        resourcePool.release((PoolAddress *)&work->motion);
        resourcePool.release(&work->page);
        resourcePool.release((PoolAddress *)&work->camera);
        destroyTask(work);
        return;
    case 100:
        if (tesshuWindowReady)
            ++work->step;
        break;
    case 101:
        if (pressed & confirmButton) {
            playChannelEffect(39, 2, MaxVolume, MaxVolume);
            tesshuWindowReady = 0;
            closeMessageWindow(tesshuWindow);
            work->step = 103;
        } else if (pressed & cancelButton) {
            tesshuWindowReady = 0;
            closeMessageWindow(tesshuWindow);
            work->step = 102;
        }
        break;
    case 102:
        if (tesshuWindowReady)
            work->step = 1;
        break;
    case 103:
        if (tesshuWindowReady) {
            work->choice = 1;
            startFade(140, ToBlack);
            work->step = 2;
        }
        break;
    }

    resetAreaDraws();
    submitModelNode(&work->background, 0);
    submitModelNode(&work->grass, 0);
}
