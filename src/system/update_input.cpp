#include "audio.h"
#include "debug_text.h"
#include "input.h"
#include "linkage.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "settings.h"
#include "stage.h"

extern "C" int sprintf(char *out, const char *format, ...);

DATA_SECTION int displayScore = 0;
DATA_SECTION signed char autoRevive[2] = {};
extern unsigned localMenuButtons, localPressedButtons;
int isSessionHost();
int suppressMenuRepeat();
void readRemoteInput();
void updateClientInput();
void updatePauseMenu();
void restoreHealth(unsigned short player);
void addStealthGauge(short amount, short player);
int updateSkillMenu(short player);
int unlockSkills(int player);

int updateInput()
{
    unsigned cheats = 0;
    int frames;
    char message[16];
    pollInput(0);
    pollInput(1);
    menuButtons[0] = repeatKeys(0);
    menuButtons[1] = repeatKeys(1);
    updatePauseMenu();

    if (onlineSessionActive()) {
        if (isSessionHost()) {
            localMenuButtons = menuButtons[0];
            localPressedButtons = pressedButtons[0];
            if (suppressMenuRepeat())
                repeatButtons[0] = 0;
        } else {
            localMenuButtons = menuButtons[0];
            localPressedButtons = pressedButtons[0];
            if (suppressMenuRepeat())
                repeatButtons[0] = 0;
        }
    } else {
        localMenuButtons = menuButtons[0];
        localPressedButtons = pressedButtons[0];
    }
    if (onlineSessionActive()) {
        if (isSessionHost())
            readRemoteInput();
        else
            updateClientInput();
    }

    if (!(missionFlags & 0x8000) && !(gameFlags & 0x02000000) && !(controllerFlags & 1))
        cheats = checkInputCodes();
    // The retail build still contains handlers for several masked-out codes.
    cheats &= 0xf1b0fff3;
    if (cheats & HealFirst) {
        restoreHealth(0);
        pressedButtons[0] |= Start;
    }
    if (cheats & HealSecond) {
        restoreHealth(1);
        pressedButtons[1] |= Start;
    }
    if (inputCodes & FirstSkillMenu) {
        if (getGameMode() == InMission) {
            if (updateSkillMenu(0))
                inputCodes &= ~FirstSkillMenu;
        } else {
            inputCodes &= ~FirstSkillMenu;
        }
    } else if (cheats & FirstSkillMenu) {
        inputCodes |= FirstSkillMenu;
    }
    if (cheats & (ReviveFirst | ReviveSecond)) {
        if (cheats & ReviveFirst) {
            autoRevive[0] ^= 1;
            pressedButtons[0] |= Start;
        } else {
            autoRevive[1] ^= 1;
            pressedButtons[1] |= Start;
        }
    }
    if (cheats & AddStealth) {
        addStealthGauge(4, 0);
        if (gameFlags & PlayerOneConnected)
            pressedButtons[0] |= Start;
    }
    if (cheats & FillStealth) {
        missionStats[0].stealthGauge = 32;
        addStealthGauge(4, 0);
        if (gameFlags & PlayerOneConnected)
            pressedButtons[0] |= Start;
    }
    if (inputCodes & SecondSkillMenu) {
        if (getGameMode() == InMission) {
            if (updateSkillMenu(1))
                inputCodes &= ~SecondSkillMenu;
        } else {
            inputCodes &= ~SecondSkillMenu;
        }
    } else if (cheats & SecondSkillMenu) {
        inputCodes |= SecondSkillMenu;
    }
    if (cheats & ScoreDisplay) {
        displayScore ^= 1;
        if (gameFlags & PlayerOneConnected)
            pressedButtons[0] |= Start;
    }
    if (displayScore && getGameMode() == InMission) {
        setTextMode(1);
        sprintf(message, "SCORE:%d", missionScore(0));
        glyphWidth = 8;
        glyphHeight = 8;
        drawDebugText(16, 148, message);
        frames = getTimer(MissionFrames);
        sprintf(message, "TIME %03d:%02d", frames / 3600, frames % 3600 / 60);
        drawDebugText(16, 156, message);
        glyphWidth = 12;
        glyphHeight = 12;
        setTextMode(0);
    }
    if (cheats & ScoreBonus) {
        ++missionStats[0].scoreBonuses;
        if (gameFlags & PlayerOneConnected)
            pressedButtons[0] |= Start;
    }
    if (cheats & EnableItems)
        inputCodes |= EnableItems;
    if (cheats & Restock)
        inputCodes |= Restock;
    if (cheats & ItemMenuOption)
        inputCodes |= ItemMenuOption;
    if (cheats & AllCharacters) {
        progress.unlocks = 0xfffff;
        playOnChannel(77, 8);
    }
    if (cheats & AllMissions)
        inputCodes |= AllMissions;
    if (cheats & AllLayouts)
        inputCodes |= AllLayouts;
    if (cheats & ToggleMode) {
        inputCodes |= ToggleMode;
        if (gameFlags & PlayerOneConnected)
            pressedButtons[0] |= Start;
    }
    if (cheats & MultiplyFirst) {
        inputCodes ^= MultiplyFirst;
        pressedButtons[0] |= Start;
    }
    if (cheats & MultiplySecond) {
        inputCodes ^= MultiplySecond;
        pressedButtons[1] |= Start;
    }
    if (cheats & ReviveActors) {
        inputCodes |= ReviveActors;
        pressedButtons[0] |= Start;
    }
    if (cheats & SaveOption) {
        signed char flags = progress.flags[1];
        inputCodes ^= SaveOption;
        flags &= ~1;
        if (inputCodes & SaveOption) {
            playOnChannel(47, 0);
            flags |= 1;
        } else {
            playOnChannel(46, 0);
        }
        progress.flags[1] = flags;
    }
    if (cheats & UnlockAll) {
        int player, layout, missions, mission;
        inputCodes |= ItemMenuOption;
        grantAllItems();
        for (player = 0; player < 3; ++player) {
            missions = player == 2 ? 8 : player == 1 ? 12 : 13;
            for (mission = 0; mission < missions; ++mission) {
                for (layout = 0; layout < 3; ++layout) {
                    if (progress.missions[player][mission].rank[layout] < 0)
                        progress.missions[player][mission].rank[layout] = 0;
                }
                if (mission < 11)
                    progress.missions[player][mission].flag0c = 1;
            }
        }
        gameSave.flags |= 1;
        progress.unlocks = 0xfffff;
        for (player = 0; player < 6; ++player) {
            if (progress.extra[player].rank[0] < 0)
                progress.extra[player].rank[0] = 0;
        }
        playOnChannel(76, 8);
    }
    if (cheats & BoostDamage) {
        inputCodes ^= BoostDamage;
        pressedButtons[0] |= Start;
    }
    if ((cheats & FirstSkills) && getGameMode() == InMission) {
        unlockSkills(0);
        pressedButtons[0] |= Start;
    }
    if ((cheats & SecondSkills) && getGameMode() == InMission) {
        unlockSkills(1);
        pressedButtons[1] |= Start;
    }
    if (cheats & TitleOption) {
        playOnChannel(29, 8);
        inputCodes |= TitleOption;
    }
    if (cheats & ExtraMission) {
        playOnChannel(45, 8);
        if (progress.missions[0][12].rank[0] < 0)
            progress.missions[0][12].rank[0] = 0;
    }
    if (gameLanguage == English || gameLanguage == French) {
        if (cheats & RegionalOption) {
            gameSave.flags |= 1;
            playOnChannel(27, 8);
        }
    }
    return 1;
}
