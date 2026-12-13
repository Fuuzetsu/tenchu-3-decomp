#include "audio.h"
#include "input.h"
#include "options.h"
#include "screen.h"

void startOptionSound(unsigned short sound, short interval)
{
    OptionSound *repeat = (OptionSound *)createTask(updateOptionSound, 30010, sizeof(OptionSound), "SELop");
    repeat->phase = 0;
    repeat->sound = sound;
    repeat->interval = gameFlags & Timing50Hz ? (short)(interval * 50 / 60) + 1 : interval;
}

void updateOptionSound(void *data)
{
    OptionSound *repeat = (OptionSound *)data;
    if (!((sharedButtons | sharedStickButtons) & (Left | Right))) {
        destroyTask(repeat);
        return;
    }
    switch (repeat->phase) {
    case 0:
        playChannelEffect(repeat->sound, 2, 0x3fff, 0x3fff);
        repeat->frames = repeat->interval;
        ++repeat->phase;
        // Count the playback frame too.
    case 1:
        if (--repeat->frames <= 0)
            --repeat->phase;
        break;
    }
}
