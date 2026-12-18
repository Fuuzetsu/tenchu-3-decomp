#include "audio.h"
#include "character.h"
#include "enemy_data.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "mission_selection.h"
#include "movie.h"
#include "packet_api.h"
#include "save.h"
#include "screen.h"
#include "stage_props.h"
#include "texture_cache.h"
#include "title.h"

void updateMissionSelection(void *data)
{
    RectPacket box;
    unsigned short hero;
    signed char lastMission;
    TexturedPacket *fog;
    signed char ranking;
    SpritePacket *drop;
    short *coordinates;
    SpritePacket *output;
    int i, x, y;
    MissionSelection *current = (MissionSelection *)data;
    hero = stageLayout;
    lastMission = hero == Tesshu ? 7 : 11;

    switch (current->phase) {
    case 0:
        finishFade(FromBlack);
        ++current->phase;
    case 1:
        current->oldMission = current->mission;
        current->oldLayout = current->layout;
        output = &current->labels[6];
        drop = &current->labels[7];
        x = 74 << 4;
        output->corners[0].x -= x;
        output->uv[0].u -= x;
        drop->corners[0].x -= x;
        drop->corners[1].x -= x;
        if (output->uv[0].u <= 8) {
            for (i = 6; i <= 7; ++i)
                buildSprite(&current->labels[i], &missionLabels[i]);
            ++current->phase;
        }
        break;
    case 2:
        if (inputCodes & AllMissions) {
            for (i = 0; i <= lastMission; ++i) {
                if (progress.missions[hero][i].rank[0] < 0)
                    progress.missions[hero][i].rank[0] = 0;
            }
            inputCodes &= ~AllMissions;
        }
        if (inputCodes & AllLayouts) {
            for (i = 1; i < 3; ++i) {
                if (progress.missions[hero][current->mission].rank[i] < 0)
                    progress.missions[hero][current->mission].rank[i] = 0;
            }
            inputCodes &= ~AllLayouts;
        }
        current->oldMission = current->mission;
        current->oldLayout = current->layout;

        // Horizontal movement skips any locked layouts.
        if (menuButtons[0] & Left) {
            for (;;) {
                --current->layout;
                if (current->layout < 0) {
                    current->layout = current->oldLayout;
                    break;
                }
                if (progress.missions[hero][current->mission].rank[current->layout] >= 0)
                    break;
            }
        }
        if (menuButtons[0] & Right) {
            for (;;) {
                ++current->layout;
                if (current->layout > 2) {
                    current->layout = current->oldLayout;
                    break;
                }
                if (progress.missions[hero][current->mission].rank[current->layout] >= 0)
                    break;
            }
        }

        // A new mission tries the same layout first, then lower ones.
#define FIND_LAYOUT() \
        for (;;) { \
            if (progress.missions[hero][current->mission].rank[current->layout] >= 0) \
                break; \
            --current->layout; \
            if (current->layout < 0) { \
                current->mission = current->oldMission; \
                current->layout = current->oldLayout; \
                break; \
            } \
        }
        if (menuButtons[0] & Up) {
            --current->mission;
            if (current->mission < 0) {
                current->mission = current->oldMission;
                break;
            }
            FIND_LAYOUT()
        }
        if (menuButtons[0] & Down) {
            ++current->mission;
            if (current->mission > lastMission) {
                current->mission = current->oldMission;
                break;
            }
            FIND_LAYOUT()
        }
#undef FIND_LAYOUT
        if (current->mission != current->oldMission || current->layout != current->oldLayout) {
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
            closeMovie();
            openMovie(mapPreviewMovies[missionStage(hero, current->mission)], 1);
            if (gameFlags & Timing50Hz)
                setMovieRate(25);
            else
                setMovieRate(30);
            movieFullScreen = 0;
        }
        if (pressedButtons[0] & confirmButton) {
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            currentStage = missionStage(hero, current->mission);
            enemyLayout = current->layout;
            current->result = 1;
            ++current->phase;
            break;
        }
        if (pressedButtons[0] & cancelButton) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->result = 2;
            ++current->phase;
            break;
        }
        break;
    case 3:
        if (musicState() == MusicPlaying && !fadeMusic(1100))
            break;
        startFade(30, ToBlack);
        ++current->phase;
        break;
    case 4:
        if (!fadeComplete())
            break;
        closeMovie();
        textureCache.releaseGroup("select_mission_E.con");
        *current->choice = current->result;
        destroyTask(current);
        return;
    }

    if (current->mission < 10) {
        current->scroll -= 16;
        if (current->scroll < 0)
            current->scroll = 0;
    } else {
        current->scroll += 16;
        if (current->scroll > 128)
            current->scroll = 128;
    }
    output = &current->labels[1];
    buildSprite(output, &missionLabels[1]);
    output->corners[0].y -= (current->scroll >> 1) << 4;
    output->corners[1].y -= (current->scroll >> 1) << 4;

    coordinates = missionMarkers[missionStage(hero, current->mission)];
    x = (*coordinates + 1728) << 4;
    ++coordinates;
    y = ((*coordinates >> 1) + 1936) << 4;
    output = &current->labels[5];
    drop = &current->labels[4];
    if (current->mission != current->oldMission) {
        output->corners[0].x = x + (120 << 4);
        output->corners[0].y = y - (120 << 4);
        drop->corners[0].x = x + (240 << 4);
        drop->corners[0].y = y + (4 << 4);
        drop->rgba = 0x00808080;
    }
    output->corners[0].x -= 15 << 4;
    output->corners[0].y += 15 << 4;
    drop->corners[0].x -= 30 << 4;
    drop->corners[0].y += 3 << 4;
    drop->rgba += 0x0c000000;
    if (output->corners[0].x < x) {
        output->corners[0].x = x;
        output->corners[0].y = y;
        drop->corners[0].x = x;
        drop->corners[0].y = y + (28 << 4);
        drop->rgba = 0x80808080;
    }
    output->corners[1].x = output->corners[0].x + output->width;
    output->corners[1].y = output->corners[0].y + output->height;
    drop->corners[1].x = drop->corners[0].x + drop->width;
    drop->corners[1].y = drop->corners[0].y + drop->height;

#include "mission_overlay.inl"
}
