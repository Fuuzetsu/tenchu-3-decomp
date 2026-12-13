#include "audio.h"
#include "block_pool.h"
#include "character.h"
#include "character_menu.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "linkage.h"
#include "portrait_flame.h"
#include "settings.h"
#include "stage_resources.h"
#include "texture_cache.h"

// Three figures followed by the two sides of the set. The first four
// entries are local light indices, followed by the ambient color index.
DATA_SECTION SelectionLightSet rikimaruLights[5] = {
    {1, 2, 3}, {0, 5, 6}, {0, 8, 9}, {10, 0, 0, 0, 1}, {13, 0, 0, 0, 1}
};
DATA_SECTION SelectionLightSet ayameLights[5] = {
    {0, 2, 3}, {4, 5, 6}, {0, 8, 9}, {11, 0, 0, 0, 1}, {14, 0, 0, 0, 1}
};
DATA_SECTION SelectionLightSet tesshuLights[5] = {
    {0, 2, 3}, {0, 5, 6}, {7, 8, 9}, {12, 0, 0, 0, 1}, {15, 0, 0, 0, 1}
};
DATA_SECTION SelectionLightSet *portraitLights[3] = {rikimaruLights, tesshuLights, ayameLights};
DATA_SECTION short selectionOrder[3] = {Rikimaru, Tesshu, Ayame};

SelectionSound *delaySelectionSound(CharacterMenu *menu, int sound, int channel, unsigned delay)
{
    SelectionSound *task = (SelectionSound *)createTask(playSelectionSound, 48, sizeof(SelectionSound), "waitSE");
    task->channel = channel;
    task->delay = delay;
    task->start = getTimer(UnpausedFrames);
    task->sound = sound;
    return task;
}

void playSelectionSound(void *data)
{
    SelectionSound *task = (SelectionSound *)data;
    if (getTimer(UnpausedFrames) - task->start >= task->delay) {
        playChannelEffect(task->sound, task->channel, 0x3fff, 0x3fff);
        destroyTask(task);
    }
}

void updateCharacterMenu(void *data)
{
    int field;
    Vec4 origin;
    int particles;
    unsigned edge;
    float flameSize;
    SelectionLightSet *commands;
    int character, nHaze, group;
    unsigned down;
    CharacterMenu *current = (CharacterMenu *)data;
    down = heldButtons[0] | stickButtons[0];
    edge = pressedButtons[0] | stickPressed[0];
    switch (current->phase) {
    case 0:
        current->previous = -1;
        current->cursor = 0;
        ++current->phase;
        break;
    case 1:
        for (group = 0; group < 6; ++group)
            for (field = 0; field < 8; ++field)
                current->lightSets[group][field] = 0;
        current->lightSets[0][4] = 1;
        current->lightSets[1][4] = 1;
        current->visible = 0x30;
        startFade(50, FromBlack);
        current->timer = 20;
        ++current->phase;
        break;
    case 2:
        if (--current->timer < 0) {
            current->signals |= BeginEntrance;
            current->visible |= 0xc00;
            ++current->phase;
        }
        break;
    case 3:
        if (!(current->signals & EntranceComplete))
            break;
        ++current->phase;
        break;
    case 4:
        startFade(100, FromWhite);
        playChannelEffect(39, 2, 0x3fff, 0x3fff);
        ++current->phase;
        // Fall through.
    case 5:
        if (playMusic(10))
            ++current->phase;
        break;
    case 6:
        current->signals |= EnableSelection;
        current->visible = 0xffff;
        current->phase = 100;
        break;
    case 100:
        if (current->layout == 1) {
            if (edge & Left) {
                --current->cursor;
                if (current->cursor < 0)
                    current->cursor = 0;
                else
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
            }
            if (edge & Right) {
                ++current->cursor;
                if (current->cursor > 2)
                    current->cursor = 2;
                else
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
            }
        } else {
            // Tesshu's center position is skipped until he is unlocked.
            if (edge & Left) {
                if (current->cursor != 0)
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
                current->cursor = 0;
            }
            if (edge & Right) {
                if (current->cursor != 2)
                    playChannelEffect(38, 1, 0x3fff, 0x3fff);
                current->cursor = 2;
            }
        }
        if (edge & cancelButton) {
            playChannelEffect(52, 2, 0x3fff, 0x3fff);
            current->result = 1;
            current->phase = 800;
        }
        if (edge & confirmButton) {
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            startFade(4, FromWhite);
            current->visible &= ~ShowShadow;
            current->result = 2;
            current->phase = 700;
        }

        commands = portraitLights[current->cursor];
        for (group = 0; group < 3; ++group)
            for (field = 0; field < 6; ++field)
                current->lightSets[group + 2][field] = commands[group][field];
        for (group = 0; group < 6; ++group) {
            current->lightSets[0][group] = commands[3][group];
            current->lightSets[1][group] = commands[4][group];
        }
        if (current->cursor != current->previous) {
            switch (current->cursor) {
            case 0:
                if (releaseLanguage == Japanese) {
                    origin.x = -13.899725f;
                    origin.y = -130.09927f;
                    origin.z = -166.59427f;
                    origin.w = 1;
                    flameSize = 9.4209023f;
                    particles = 205;
                    nHaze = 15;
                } else {
                    origin.x = -18.249821f;
                    origin.y = -127.59951f;
                    origin.z = -147.49823f;
                    origin.w = 1;
                    flameSize = 20.611055f;
                    particles = 300;
                    nHaze = 20;
                }
                if (current->flame) {
                    destroyTask(current->flame);
                    current->flame = 0;
                }
                current->flame = startPortraitFlame(&origin, flameSize, particles);
                if (current->haze) {
                    destroyTask(current->haze);
                    current->haze = 0;
                }
                current->haze = startPortraitHaze(&origin, flameSize, nHaze);
                startFade(2, FromWhite);
                current->pose[0] = GainFocus;
                current->pose[1] = LoseFocus;
                current->pose[2] = LoseFocus;
                break;
            case 1:
                if (releaseLanguage == Japanese) {
                    origin.x = 0.99996001f;
                    origin.y = -132.59898f;
                    origin.z = -161.19707f;
                    origin.w = 1;
                    flameSize = 9.9548635f;
                    particles = 200;
                    nHaze = 15;
                } else {
                    origin.x = 1.79996f;
                    origin.y = -131.1993f;
                    origin.z = -146.19937f;
                    origin.w = 1;
                    flameSize = 15.129906f;
                    particles = 240;
                    nHaze = 20;
                }
                if (current->flame) {
                    destroyTask(current->flame);
                    current->flame = 0;
                }
                current->flame = startPortraitFlame(&origin, flameSize, particles);
                if (current->haze) {
                    destroyTask(current->haze);
                    current->haze = 0;
                }
                current->haze = startPortraitHaze(&origin, flameSize, nHaze);
                startFade(2, FromWhite);
                current->pose[0] = LoseFocus;
                current->pose[1] = LoseFocus;
                current->pose[2] = GainFocus;
                break;
            case 2:
                if (releaseLanguage == Japanese) {
                    origin.x = 14.999948f;
                    origin.y = -129.69951f;
                    origin.z = -162.69699f;
                    origin.w = 1;
                    flameSize = 9.9988604f;
                    particles = 205;
                    nHaze = 15;
                } else {
                    origin.x = 19.149961f;
                    origin.y = -127.59951f;
                    origin.z = -146.4993f;
                    origin.w = 1;
                    flameSize = 14.839509f;
                    particles = 260;
                    nHaze = 20;
                }
                if (current->flame) {
                    destroyTask(current->flame);
                    current->flame = 0;
                }
                current->flame = startPortraitFlame(&origin, flameSize, particles);
                if (current->haze) {
                    destroyTask(current->haze);
                    current->haze = 0;
                }
                current->haze = startPortraitHaze(&origin, flameSize, nHaze);
                startFade(2, FromWhite);
                current->pose[0] = LoseFocus;
                current->pose[1] = GainFocus;
                current->pose[2] = LoseFocus;
                break;
            }
        }
        current->previous = current->cursor;
        break;
    case 700:
        if (musicState() == MusicPlaying && !fadeMusic(550))
            break;
        character = selectionOrder[current->cursor];
        stageLayout = character;
        current->pose[character] = ConfirmPose;
        ++current->phase;
        // Fall through.
    case 701:
        if (!(current->signals & ConfirmationComplete))
            break;
        current->timer = 10;
        ++current->phase;
        break;
    case 702:
        if (--current->timer < 0)
            ++current->phase;
        break;
    case 703:
        startFade(1, ToBlack);
        current->phase = 900;
        break;
    case 800:
        if (musicState() == MusicPlaying && !fadeMusic(550))
            break;
        startFade(30, ToBlack);
        ++current->phase;
        break;
    case 801:
        if (fadeComplete())
            current->phase = 900;
        break;
    case 900:
        if (current->flame)
            destroyTask(current->flame);
        if (current->haze)
            destroyTask(current->haze);
        destroyTask(stageWind);
        stageWind = 0;
        current->closing = 1;
        current->timer = 4;
        ++current->phase;
        break;
    case 901:
        if (--current->timer < 0)
            ++current->phase;
        break;
    case 902:
        resourcePool.release((PoolAddress *)&current->motion);
        textureCache.releaseGroup("charselect.con");
        textureCache.releaseGroup("chr_sel_effect_E.con");
        ++current->phase;
        break;
    case 903:
        *current->choice = current->result;
        destroyTask(current);
        break;
    }
}
