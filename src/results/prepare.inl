#include "result_task.h"
#include "character.h"
#include "enemy_data.h"
#include "fade.h"
#include "packet_api.h"
#include "resource.h"
#include "save.h"
#include "settings.h"
#include "stage.h"
#include "stage_resources.h"
#include "texture_cache.h"

#define STEALTH_BONUS(count) (450 - ((count) * 30 + ((count) ? 150 : 0)))

#ifdef STAGE_28_RESULTS
void updateStage28Results(void *data)
#else
void updateResults(void *data)
#endif
{
    ResultTask *display = (ResultTask *)data;
    MissionStats *results = &missionStats[display->player];
    Inventory *stockpile = &inventoryStorage.players[display->player];
    int index;
#ifndef STAGE_28_RESULTS
    short rewardCandidates[12];
#endif
    PoolAddress artwork;
    int total = 0; // Initialized but never read by either callback.
    SpritePacket *part;
#ifndef STAGE_28_RESULTS
    signed char drawCount;
#endif
    signed char rewardScene;
    ResultGroup *archive;
    ArchiveEntry *textures;
#ifndef STAGE_28_RESULTS
    int j;
    signed char *prizeRow;
#endif
    unsigned short endCharacter = results->character;
#ifndef STAGE_28_RESULTS
    short itemCode;
    int choice;
    signed char complete;
#endif

    switch (display->phase) {
    case 0:
        finishFade(ToBlack);
        display->time = results->time;
        if (display->time > 359994)
            display->time = 359994;
        display->stealthPoints = results->scoreBonuses * 100
            + (STEALTH_BONUS(results->timesSpotted) < 0 ? 0 : STEALTH_BONUS(results->timesSpotted))
            + (results->penaltyCount > 0 ? -200 : 0);
        display->innocentPoints = results->innocentsKilled * -50;
        display->killPoints = results->regularKills * 5;
        display->stealthKillPoints = results->stealthKills * 20;
        display->score = missionScore(display->player);

        display->rank = 5;
        if (display->score < 450)
            display->rank = 4;
        if (display->score < 350)
            display->rank = 3;
        if (display->score < 250)
            display->rank = 2;
        if (display->score < 100)
            display->rank = 1;

        saveSkills(display->player, endCharacter);
#define RECORD progress.missions[endCharacter][missionNumber]
        RECORD.cleared = 1;
        if (display->rank > RECORD.rank[enemyLayout])
            RECORD.rank[enemyLayout] = (signed char)display->rank;
        if (display->score > RECORD.score ||
            (display->score == RECORD.score && display->time < RECORD.time)) {
            RECORD.score = display->score;
            RECORD.time = display->time;
        }
#undef RECORD
#ifndef STAGE_28_RESULTS
#include "unlocks.inl"
#endif

        switch (display->rank) {
        case 1: rewardScene = MonzenScene; break;
        case 5: rewardScene = MasterScene; break;
        default:
            rewardScene = currentStage == 17 ? 10 : currentStage;
#ifdef STAGE_28_RESULTS
            // This replaces the preceding selection even when the stage isn't 28.
            rewardScene = currentStage == 28 ? 0 : currentStage;
#endif
        }
        archive = &resultGroups[gameLanguage][endCharacter][rewardScene];
        display->archive = (unsigned char *)allocateFileBuffer(64, archive->length);
        display->ready = 0;
        readResource(resultPaths[gameLanguage], display->archive, archive->offset,
                     archive->length, (signed char *)&display->ready);

        switch (display->rank) {
        case 1:
#ifndef STAGE_28_RESULTS
            if (endCharacter == Tesshu)
                textureCache.loadGroup("result_monzen_tetu_E.con", -1);
            else
#endif
                textureCache.loadGroup("result_monzen_E.con", -1);
            break;
        case 5:
#ifndef STAGE_28_RESULTS
            if (endCharacter == Tesshu)
                textureCache.loadGroup("result_master_tetu_E.con", -1);
            else
#endif
                textureCache.loadGroup("result_master_E.con", -1);
            break;
        default:
            textureCache.loadGroup("result_moji_E.con", -1);
#ifdef STAGE_28_RESULTS
            textureCache.loadGroup("result_back_ST00.con", -1);
            textureCache.loadGroup("result_rikimaru.con", -1);
#else
            switch (currentStage) {
            case 28:
            case 0: textureCache.loadGroup("result_back_ST00.con", -1); break;
            case 1: textureCache.loadGroup("result_back_ST01.con", -1); break;
            case 2: textureCache.loadGroup("result_back_ST02.con", -1); break;
            case 3: textureCache.loadGroup("result_back_ST03.con", -1); break;
            case 4: textureCache.loadGroup("result_back_ST04.con", -1); break;
            case 5: textureCache.loadGroup("result_back_ST05.con", -1); break;
            case 6: textureCache.loadGroup("result_back_ST06.con", -1); break;
            case 7: textureCache.loadGroup("result_back_ST07.con", -1); break;
            case 8: textureCache.loadGroup("result_back_ST08.con", -1); break;
            case 9: textureCache.loadGroup("result_back_ST09.con", -1); break;
            case 17: textureCache.loadGroup("result_back_ST17.con", -1); break;
            case 29: textureCache.loadGroup("result_back_ST29.con", -1); break;
            case 30: textureCache.loadGroup("result_back_ST30.con", -1); break;
            }
            if (endCharacter == Tesshu)
                textureCache.loadGroup("result_tetusyuu_E.con", -1);
            else if (endCharacter == Rikimaru)
                textureCache.loadGroup("result_rikimaru.con", -1);
            else
                textureCache.loadGroup("result_ayame.con", -1);
#endif
        }
        if (endCharacter == Tesshu)
            textureCache.loadGroup("result_tetu_hoju_E.con", -1);
        else
            textureCache.loadGroup("result_hoju_E.con", -1);

#ifdef STAGE_28_RESULTS
        switch (display->rank) {
        case 1:
            textureCache.loadGroup("rt_monzen_E.con", -1);
            break;
        case 5:
            textureCache.loadGroup("rt_kaiden_E.con", -1);
            break;
        case 4:
            textureCache.loadGroup("rt_jounin_E.con", -1);
            break;
        case 3:
            if (results->timesSpotted <= 2)
                textureCache.loadGroup("rt_chuunin1_E.con", -1);
            else
                textureCache.loadGroup("rt_chuunin2_E.con", -1);
            break;
        case 2:
            if (results->timesSpotted <= 5)
                textureCache.loadGroup("rt_genin1_E.con", -1);
            else
                textureCache.loadGroup("rt_genin2_E.con", -1);
        }
#endif

        for (index = 0; index < 12; ++index) {
            part = &display->labels[index];
            buildSprite(part, &resultLabels[index]);
            prepareSprite(part, 2);
        }
        if (releaseLanguage == Japanese) {
            for (index = 3; index <= 6; ++index) {
                part = &display->labels[index];
                buildSprite(part, &resultLabels[index + 9]);
                prepareSprite(part, 2);
            }
            if (endCharacter == Tesshu) {
                part = &display->labels[0];
                buildSprite(part, &resultLabels[16]);
                prepareSprite(part, 2);
            }
        }
        part = &display->labels[10];
        buildSprite(part, &(endCharacter == Tesshu ? tesshuRankLabels : rankLabels)[display->rank - 1]);
        prepareSprite(part, 2);

#ifndef STAGE_28_RESULTS
#include "carry.inl"
#endif
        for (index = 0; index < 13; ++index) {
            display->supplies[index].item = 0;
            display->supplies[index].count = 0;
            display->extras[index].item = 0;
            display->extras[index].count = 0;
            display->bonuses[index].item = 0;
            display->bonuses[index].count = 0;
        }
        display->masterItem = 0;
#ifndef STAGE_28_RESULTS
#include "award.inl"
#endif
        ++display->phase;
        break;

    case 1:
        if (display->ready) {
            beginResultTextures();
            display->textureCount = resultTextureCounts[endCharacter][display->rank - 1];
            switch (display->rank) {
            case 1:
                textures = monzenResults[gameLanguage][endCharacter];
                break;
            case 5:
                textures = masterResults[releaseLanguage == 6 ? 6 : gameLanguage][endCharacter];
                artwork = unpackEntry(display->archive, &textures[display->textureCount]);
                uploadResultPage(artwork, 1);
                resourcePool.release(&artwork);
                break;
            default:
                // Unlike the file read above, the index lookup keeps stage 28.
                // Its address runs into a later character's group of entries.
#ifdef _MSC_VER
                textures = stageResults[gameLanguage][endCharacter][currentStage == 17 ? 10 : currentStage];
#else
                // Resolve the same physical row within the full array on hosts
                // that check the eleven-element inner bound.
                int row = (gameLanguage * 3 + endCharacter) * 11 + (currentStage == 17 ? 10 : currentStage);
                textures = stageResults[row / 33][row / 11 % 3][row % 11];
#endif
            }
            for (index = 0; index < display->textureCount; ++index)
                display->slots[index] = loadResultTexture(display->archive, &textures[index], 0);

            if (display->rank > 1 || endCharacter == Tesshu) {
                ResultBackdrop *back = (ResultBackdrop *)createTask(
                    resultBackgrounds[display->rank - 1], 29990, sizeof(ResultBackdrop), "resbk");
                back->screen = display;
                back->choice = display->choice;
                back->phase = 0;
                display->ready = 1;
            } else {
                MonzenTask *animation = (MonzenTask *)createTask(showMonzen, 29990, sizeof(MonzenTask), "monze");
                animation->screen = display;
                animation->choice = display->choice;
                animation->phase = 0;
                PoolAddress content = unpackEntry(display->archive, &textures[6]);
                uploadResultPage(content, 0);
                resourcePool.release(&content);
                animation->camera = unpackEntry(display->archive, &textures[7]);
                animation->motion = unpackEntry(display->archive, &textures[8]);
                animation->scene = unpackEntry(display->archive, &textures[9]);
                animation->doors = unpackEntry(display->archive, &textures[10]);
                animation->textures = unpackEntry(display->archive, &textures[11]);
                display->ready = 0;
            }
            freeFileBuffer(display->archive);
            display->skip = 0;
            ++display->phase;
        }
        break;

    case 2:
        if (display->ready) {
            packetCursor = resetPacketBlend(packetCursor);
            packetCursor = packetStatePair(packetCursor, 1, 1);
            packetCursor = setPacketBlend(packetCursor, 68);
            packetCursor = packetState(packetCursor, 0);
            display->selection = 0;
            display->step = 0;
            display->phase = 0;
            display->update = showResultScores;
        }
        break;
    }
}
