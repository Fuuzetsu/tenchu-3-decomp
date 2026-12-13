#include "audio.h"
#include "character.h"
#include "enemy_data.h"
#include "environment.h"
#include "fade.h"
#include "mission.h"
#include "results.h"
#include "save.h"
#include "stage_resources.h"

void prepareMissionMenu();
int checkEffectVolumes(unsigned short left, unsigned short right, unsigned short other);

void showResults(void *data)
{
    Mission *flow = (Mission *)data;
    short layout;
    int limit = 12;
    switch (flow->phase) {
    case 0:
        prepareMissionMenu();
        screenEffects &= ~BlendModeMask;
        setFog(4000, 5000, 0, 0, 0, 0, 1);
        screenEffects |= FogOverride;
        if (currentStage != 26) {
            changeGameMode(11);
            flow->phase = 100;
            gameFlags |= 0x1000000;
            break;
        }
        releaseMissionScene(currentStage);
        currentStage = missionStage(stageLayout, missionNumber);
        loadPlayerSounds(stageLayout, 1);
        ++flow->phase;
    case 1:
        if (!playerSoundsReady())
            break;
        changeMissionProcess(data, selectMission);
        changeGameMode(MissionScreen);
        break;
    case 100:
        switch (musicState()) {
        case MusicIdle:
            flow->phase = 105;
            break;
        case MusicFading:
            flow->phase = 104;
            break;
        case MusicPlaying:
        case MusicStopped:
            flow->phase = 103;
            break;
        }
        break;
    case 103:
        if (closeMusic())
            ++flow->phase;
        break;
    case 104:
        if (musicState() == MusicIdle)
            ++flow->phase;
        break;
    case 105:
        if (!loadMusic(4))
            break;
        flow->menuChoice = 0;
        openResults(&flow->menuChoice, 0);
        startFade(20, FromBlack);
        flow->phase = 500;
        break;
    case 500:
        switch (flow->menuChoice) {
        case 0: return;
        case 2: flow->resumePhase = 700; break;
        case 1: flow->resumePhase = 800; break;
        case 3: flow->resumePhase = 600; break;
        }
        if (currentStage == 28)
            flow->resumePhase = 600;
        ++flow->phase;
    case 501:
        switch (musicState()) {
        case MusicIdle:
        case MusicFading:
            ++flow->phase;
            break;
        case MusicPlaying:
        case MusicStopped:
            if (closeMusic())
                ++flow->phase;
            break;
        }
        break;
    case 502:
        if (musicState() != MusicIdle)
            break;
        releaseMissionScene(currentStage);
        if (!saveAfterMission(flow)) {
            flow->phase = flow->resumePhase;
            break;
        }
        screenEffects &= ~BlendModeMask;
        finishFade(FromBlack);
        screenEffects |= FogOverride;
        prepareMissionMenu();
        setFog(4000, 5000, 0, 0, 0, 0, 1);
        screenEffects |= FogOverride;
        ++flow->phase;
    case 503:
        if (!missionSaveFinished(flow))
            break;
        gameFlags |= 0x1000000;
        flow->phase = flow->resumePhase;
        break;
    case 600:
        if (musicState() != MusicIdle)
            break;
        ++flow->phase;
    case 601:
        checkEffectVolumes(0, 0, 0);
        ++flow->phase;
        break;
    case 602:
        returnToTitle(data);
        if (currentStage == 28)
            titleReturn = 1;
        break;
    case 700:
        if (musicState() != MusicIdle)
            break;
        ++flow->phase;
    case 701:
        checkEffectVolumes(0, 0, 0);
        ++flow->phase;
        break;
    case 702:
        changeMissionProcess(data, selectMissionItems);
        changeGameMode(ItemScreen);
        break;
    case 800:
        if (stageLayout == Tesshu)
            limit = 8;
        if (currentStage == 17)
            limit = 0;
        ++missionNumber;
        if (missionNumber >= limit) {
            ++flow->phase;
            break;
        }
        flow->phase = 900;
        break;
    case 801:
        if (musicState() != MusicIdle)
            break;
        ++flow->phase;
    case 802:
        checkEffectVolumes(0, 0, 0);
        ++flow->phase;
        break;
    case 803:
        returnToTitle(data);
        break;
    case 900:
        currentStage = missionStage(stageLayout, missionNumber);
        // Keep the highest available layout up to the one just played.
        for (layout = enemyLayout; layout >= 0; --layout) {
            if (progress.missions[stageLayout][missionNumber].rank[layout] >= 0)
                break;
        }
        enemyLayout = layout;
        if (enemyLayout < 0) {
            enemyLayout = 0;
            progress.missions[stageLayout][missionNumber].rank[enemyLayout] = 0;
        }
        changeMissionProcess(data, showMissionPreview);
        changeGameMode(10);
        break;
    }
}
