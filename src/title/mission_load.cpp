#include "audio.h"
#include "character.h"
#include "fade.h"
#include "game_state.h"
#include "mission_selection.h"
#include "movie.h"
#include "save.h"
#include "screen.h"
#include "stage_props.h"
#include "texture_cache.h"

MissionSelection *openMissionSelection(unsigned *choice)
{
    MissionSelection *menu = (MissionSelection *)createTask(
        loadMissionSelection, 30000, sizeof(MissionSelection), "SlMsn");
    *choice = 0;
    menu->choice = choice;
    menu->phase = 0;
    return menu;
}

void loadMissionSelection(void *data)
{
    int length;
    MissionSelection *cursor = (MissionSelection *)data;
    int index;
    SpritePacket *label;
    unsigned short hero = stageLayout;

    switch (cursor->phase) {
    case 0:
        if (!loadLoopingMusic(10))
            break;
        ++cursor->phase;
    case 1:
        finishFade(ToBlack);
        gameFlags |= 0x1000000;
        for (index = 0; index < 20; ++index)
            buildSprite(&cursor->labels[index], &missionLabels[index]);

        // Collapse the banner against its right edge and slide the cap over.
        label = &cursor->labels[6];
        length = label->width;
        label->corners[0].x = label->corners[1].x;
        label->uv[0].u = length + 8;
        label->uv[1].u = length - 8;
        label = &cursor->labels[7];
        label->corners[0].x += length;
        label->corners[1].x += length;
        ++cursor->phase;
    case 2:
        if (!textureCache.loadGroup("select_mission_E.con", 0x200000))
            break;
        ++cursor->phase;
        break;
    case 3:
        ++cursor->phase;
    case 4:
        gameFlags &= ~0x1800000;
        cursor->mission = 0;
        cursor->layout = 0;
        cursor->oldLayout = -1;
        cursor->oldMission = -1;
        cursor->frontU = 0;
        cursor->backU = 0.5f;
        cursor->scroll = 0;
        for (; progress.missions[hero][cursor->mission].rank[0] < 0; ++cursor->mission)
            ;
        openMovie(mapPreviewMovies[missionStage(hero, cursor->mission)], 1);
        if (gameFlags & Timing50Hz)
            setMovieRate(25);
        else
            setMovieRate(30);
        movieFullScreen = 0;
        ++cursor->phase;
    case 5:
        if (!playMusic(10))
            break;
        cursor->phase = 0;
        cursor->update = updateMissionSelection;
    }
}
