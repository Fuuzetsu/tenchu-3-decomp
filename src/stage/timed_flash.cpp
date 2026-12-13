#include "timed_flash.h"
#include "screen.h"
#include "stage.h"

void redrawTimedFlash(void *data)
{
    TimedFlash *flash = (TimedFlash *)data;
    if ((stageSignals & EndStage) || flash->phase >= 4) {
        destroyTask((Task *)data);
        return;
    }
    drawScreenQuad(0xffffff, (flash->alpha << 24) + 0x808080, 1, 1);
}

void updateTimedFlash(void *data)
{
    TimedFlash *flash = (TimedFlash *)data;
    if ((stageSignals & EndStage) || flash->phase >= 4) {
        destroyTask((Task *)data);
        return;
    }
    switch (flash->phase) {
    case 0:
        if (gameFlags & Timing50Hz) {
            if (flash->hold > 1)
                flash->hold = flash->hold * 50 / 60;
            if (flash->fade > 1)
                flash->fade = flash->fade * 50 / 60;
        }
        ++flash->phase;
    case 1:
        if (--flash->hold > 0) {
            drawScreenQuad(0xffffff, 0xff808080, 1, 1);
            break;
        }
        ++flash->phase;
    case 2:
        flash->alpha = 255;
        if (flash->fade > 0)
            flash->step = 255 / flash->fade;
        else {
            flash->step = 0;
            flash->phase = 4;
            break;
        }
        ++flash->phase;
    case 3:
        if (--flash->fade >= 0) {
            flash->alpha -= flash->step;
            drawScreenQuad(0xffffff, (flash->alpha << 24) + 0x808080, 1, 1);
            break;
        }
        ++flash->phase;
    }
}

TimedFlash *startTimedFlash(short hold, short fade)
{
    TimedFlash *flash = 0;
    flash = (TimedFlash *)createTask(updateTimedFlash, 0x59d8, sizeof(TimedFlash), "T-FADE");
    if (flash) {
        flash->hold = hold;
        flash->fade = fade;
        flash->phase = 0;
        flash->alpha = 255;
        flash->step = 0;
        flash->alternate = redrawTimedFlash;
    }
    // The first draw is unconditional and the caller never gets a handle.
    drawScreenQuad(0xffffff, 0xff808080, 1, 1);
    return 0;
}
