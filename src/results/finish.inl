#include "audio.h"
#include "character.h"
#include "environment.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "packet_api.h"
#include "stage.h"
#include "texture_cache.h"

#ifdef STAGE_28_RESULTS
void showStage28Verdict(void *data)
#else
void showResultRewards(void *data)
#endif
{
    ResultTask *task = (ResultTask *)data;
    unsigned buttons = pressedButtons[0];
#ifdef STAGE_28_RESULTS
    SpritePacket *picture;
#else
    short available;
    RewardDisplay *award;
#endif
    switch (task->phase) {
    case 0:
        task->skip = 0;
        task->step = 0;
#ifdef STAGE_28_RESULTS
        buildSprite(&task->labels[0], &verdictLayout);
        prepareSprite(&task->labels[0], 2);
        ++task->phase;
        gameFlags &= ~0x1800000;
#else
        if (missionStats[task->player].character == Tesshu)
            task->phase = 10;
        else
            ++task->phase;
#endif
        break;
    case 1:
#ifdef STAGE_28_RESULTS
        task->phase = 100;
        break;
#else
        for (;;) {
            if (rewardCues[task->step].line < 0) {
                task->phase = 100;
                break;
            }
            switch (rewardCues[task->step].line) {
            case RewardHeader: available = -1; break;
            case RefillItems: available = task->supplies[0].item; break;
            case NewItems: available = task->extras[0].item; break;
            case BonusItems: available = task->bonuses[0].item; break;
            case MasterItem: available = task->masterItem; break;
            }
            if (available) {
                award = (RewardDisplay *)createTask(showRewardLine, 30010, sizeof(RewardDisplay), "Ritem");
                award->screen = task;
                award->phase = 0;
                award->step = task->step;
                if (!task->skip) {
                    task->ready = 0;
                    ++task->phase;
                    break;
                }
            }
            ++task->step;
        }
        if (task->phase == 100)
            break;
#endif
    case 2:
        if (buttons & (ButtonA | ButtonB)) {
            task->skip = 1;
            --task->phase;
            break;
        }
        if (task->ready) {
            ++task->step;
            --task->phase;
        }
        break;
#ifndef STAGE_28_RESULTS
    case 10:
        award = (RewardDisplay *)createTask(showResultMoney, 30010, sizeof(RewardDisplay), "Money");
        award->screen = task;
        award->phase = 0;
        task->ready = 0;
        ++task->phase;
    case 11:
        if (buttons & (ButtonA | ButtonB))
            task->skip = 1;
        if (task->ready)
            task->phase = 100;
        break;
#endif
    case 100:
        if (buttons & confirmButton)
            task->selection = 1;
        if (buttons & Start)
            task->selection = 2;
        if (buttons & cancelButton)
            task->selection = 3;
        if (task->selection)
            ++task->phase;
        break;
    case 101:
        playChannelEffect(39, 1, 0x3fff, 0x3fff);
        startFade(40, ToBlack);
        ++task->phase;
        break;
    case 102:
        if (fadeComplete()) {
            setFog(4000, 5000, 0, 0, 0, 0, 1);
            switch (task->rank) {
            case 1:
                if (missionStats[task->player].character == Tesshu)
                    textureCache.releaseGroup("result_monzen_tetu_E.con");
                else
                    textureCache.releaseGroup("result_monzen_E.con");
                break;
            case 5:
                if (missionStats[task->player].character == Tesshu)
                    textureCache.releaseGroup("result_master_tetu_E.con");
                else
                    textureCache.releaseGroup("result_master_E.con");
                break;
            default:
                textureCache.releaseGroup("result_moji_E.con");
#ifdef STAGE_28_RESULTS
                textureCache.releaseGroup("result_back_ST00.con");
                textureCache.releaseGroup("result_rikimaru.con");
#else
                switch (currentStage) {
                case 28:
                case 0: textureCache.releaseGroup("result_back_ST00.con"); break;
                case 1: textureCache.releaseGroup("result_back_ST01.con"); break;
                case 2: textureCache.releaseGroup("result_back_ST02.con"); break;
                case 3: textureCache.releaseGroup("result_back_ST03.con"); break;
                case 4: textureCache.releaseGroup("result_back_ST04.con"); break;
                case 5: textureCache.releaseGroup("result_back_ST05.con"); break;
                case 6: textureCache.releaseGroup("result_back_ST06.con"); break;
                case 7: textureCache.releaseGroup("result_back_ST07.con"); break;
                case 8: textureCache.releaseGroup("result_back_ST08.con"); break;
                case 9: textureCache.releaseGroup("result_back_ST09.con"); break;
                case 17: textureCache.releaseGroup("result_back_ST17.con"); break;
                case 29: textureCache.releaseGroup("result_back_ST29.con"); break;
                case 30: textureCache.releaseGroup("result_back_ST30.con"); break;
                }
                if (missionStats[task->player].character == Tesshu)
                    textureCache.releaseGroup("result_tetusyuu_E.con");
                else if (missionStats[task->player].character == Rikimaru)
                    textureCache.releaseGroup("result_rikimaru.con");
                else
                    textureCache.releaseGroup("result_ayame.con");
#endif
            }
#ifndef STAGE_28_RESULTS
            if (missionStats[task->player].character == Tesshu)
                textureCache.releaseGroup("result_tetu_hoju_E.con");
            else
#endif
                textureCache.releaseGroup("result_hoju_E.con");

#ifdef STAGE_28_RESULTS
            switch (task->rank) {
            case 1:
                textureCache.releaseGroup("rt_monzen_E.con");
                break;
            case 5:
                textureCache.releaseGroup("rt_kaiden_E.con");
                break;
            case 4:
                textureCache.releaseGroup("rt_jounin_E.con");
                break;
            case 3:
                if (missionStats[task->player].timesSpotted <= 2)
                    textureCache.releaseGroup("rt_chuunin1_E.con");
                else
                    textureCache.releaseGroup("rt_chuunin2_E.con");
                break;
            case 2:
                if (missionStats[task->player].timesSpotted <= 5)
                    textureCache.releaseGroup("rt_genin1_E.con");
                else
                    textureCache.releaseGroup("rt_genin2_E.con");
            }
#endif

            *task->choice = task->selection;
            destroyTask(task);
#ifdef STAGE_28_RESULTS
            return;
#endif
        }
        break;
    }

#ifdef STAGE_28_RESULTS
    packetCursor = resetPacketBlend(packetCursor);
    picture = &task->labels[0];
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, picture->texture);
    packetCursor = submitSprite(packetCursor, picture);
    packetCursor = packetState(packetCursor, 0);
#endif
}
