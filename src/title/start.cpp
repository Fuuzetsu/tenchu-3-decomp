#include "environment.h"
#include "fade.h"
#include "settings.h"
#include "texture_cache.h"
#include "title.h"

extern "C" void *memset(void *dest, int value, unsigned size);

void updateJapaneseTitle(void *data)
{
    TitleTask *current = (TitleTask *)data;
    int i;
    unsigned bytes;
    TitleLayer *layer;
    switch (current->phase) {
    case 0:
        if (!titleReturn) {
            finishFade(ToBlack);
            setFog(7000, 10000, 0, 0, 0, 0, 1);
        }
        bytes = titleFiles[Japanese].size;
        current->ready = 1;
        for (i = 0; i < 13; ++i) {
            buildSprite(&current->sprites[i], &japaneseTitleArt[i + 19]);
            prepareSprite(&current->sprites[i], 2);
        }
        ++current->phase;
        // Fall through.
    case 1:
        if (!current->ready)
            break;
        textureCache.loadGroup("title_E.con", -1);
        memset(&versusRecord, 0, sizeof(versusRecord));
        current->phase = 0;
        layer = (TitleLayer *)createTask(updateTitleBackground, 29950, sizeof(TitleLayer), "TBack");
        layer->menu = current;
        layer->choice = current->choice;
        layer->phase = 0;
        layer->display = 0;
        current->startTime = getTimer(UnpausedFrames);
        current->cursor = 0;
        current->display = 0;
        current->result = 0;
        current->hidden = 0;
        current->update = runJapaneseTitle;
        if (titleReturn) {
            gameFlags |= 0x1000000;
            finishFade(ToBlack);
            changeGameMode(15);
        }
        break;
    }
}

void updateLocalizedTitle(void *data)
{
    TitleTask *current = (TitleTask *)data;
    int i;
    unsigned bytes;
    switch (current->phase) {
    case 0:
        if (!titleReturn) {
            finishFade(FromWhite);
            setFog(7000, 10000, 0, 0, 0, 0, 1);
        }
        bytes = titleFiles[gameLanguage].size;
        current->ready = 0;
        current->ready = 1;
        for (i = 0; i < 18; ++i) {
            buildSprite(&current->sprites[i], &localizedTitleArt[i]);
            prepareSprite(&current->sprites[i], 2);
        }
        ++current->phase;
        // Fall through.
    case 1:
        if (!current->ready)
            break;
        textureCache.loadGroup("title_E.con", -1);
        memset(&versusRecord, 0, sizeof(versusRecord));
        current->phase = 0;
        if (!titleReturn)
            startFade(100, FromWhite);
        current->frames = 90;
        current->cursor = 0;
        current->unknown56 = 0;
        current->display = 0;
        current->blink = 0;
        current->opacity = 128;
        if (titleLanguage < 0)
            titleLanguage = releaseLanguage;
        current->update = runLocalizedTitle;
        break;
    }
}
