#include "audio.h"
#include "ayame_scene.h"
#include "fade.h"
#include "game_over.h"
#include "game_state.h"
#include "input.h"
#include "linkage.h"
#include "message_window.h"
#include "texture_cache.h"
#include "view.h"

DATA_SECTION int ayameWindowReady = 0;
DATA_SECTION MessageWindow *ayameWindow = 0;

Task *startAyameScene(int *result)
{
    AyameScene *scene = (AyameScene *)createTask(loadAyameScene, 32, sizeof(AyameScene), "over2");
    scene->step = 0;
    scene->finished = 0;
    scene->result = result;
    scene->flags = 0;
    scene->unknown40 = 0;
    scene->unknown44 = 0;
    scene->flowers[0] = 0;
    return scene;
}

void loadAyameScene(void *task)
{
    AyameScene *scene = (AyameScene *)task;
    switch (scene->step) {
    case 0:
        resetLights();
        loadStageLighting(32);
        ++scene->step;
        break;
    case 1:
    case 2:
    case 3:
    case 10:
    case 11:
    case 20:
    case 21:
        if (textureCache.loadGroup("gameover2.con", 0x200000))
            scene->step = 50;
        break;
    case 50:
        if (textureCache.loadGroup("gameover_aya_E.con", 0x200000))
            scene->step = 100;
        break;
    case 100:
        scene->update = updateAyameScene;
        scene->step = 0;
    }
}

void updateAyameScene(void *task)
{
    AyameScene *job = (AyameScene *)task;
    unsigned held = heldButtons[0];
    unsigned pressedMask = pressedButtons[0];
    unsigned released = releasedButtons[0];
    Matrix4 base;
    switch (job->step) {
    case 0:
        copyMatrix(&base, &identity);
        job->water = createWater(&base, job);
        showGameOverMessage(Ayame, 230, &job->finished);
        startFlowerCamera(job);
        gameFlags &= ~0x1800000;
        startFade(20, FromBlack);
        ++job->step;
        break;
    case 1:
        if (fadeComplete() && playMusic(30))
            ++job->step;
        // Input is already active during the fade.
    case 2:
        job->choice = 0;
        if (pressedMask & cancelButton) {
            WindowLayout layout;
            layout.type = 0;
            layout.x = 48;
            layout.y = 184;
            layout.width = 544;
            layout.height = 112;
            layout.depth = 0x04ffffff;
            ayameWindowReady = 0;
            ayameWindow = openMessageWindow<ExitPrompt>(&layout, &ayameWindowReady);
            job->step = 100;
            break;
        }
        if (pressedMask & Start)
            job->choice = 2;
        if (job->choice) {
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            startFade(140, ToBlack);
            job->step = 3;
        }
        break;
    case 3:
        if (fadeComplete()) {
            closeWater(job->water);
            job->finished = 1;
            job->step = 1000;
        }
        break;
    case 100:
        if (ayameWindowReady)
            ++job->step;
        break;
    case 101:
        if (pressedMask & confirmButton) {
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            ayameWindowReady = 0;
            closeMessageWindow(ayameWindow);
            job->step = 103;
        } else if (pressedMask & cancelButton) {
            ayameWindowReady = 0;
            closeMessageWindow(ayameWindow);
            job->step = 102;
        }
        break;
    case 102:
        if (ayameWindowReady)
            job->step = 2;
        break;
    case 103:
        if (ayameWindowReady) {
            job->choice = 1;
            startFade(140, ToBlack);
            job->step = 3;
        }
        break;
    case 1000:
        ++job->step;
        break;
    case 1001:
        ++job->step;
        break;
    case 1002:
        textureCache.releaseGroup("gameover2.con");
        textureCache.releaseGroup("gameover_aya_E.con");
        destroyTask(job);
        *job->result = job->choice;
    }
}
