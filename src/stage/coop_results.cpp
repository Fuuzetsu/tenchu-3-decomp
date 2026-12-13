#include "audio.h"
#include "environment.h"
#include "fade.h"
#include "linkage.h"
#include "mission.h"
#include "session_packet.h"

DATA_SECTION int resumeLobby = 0;
void prepareMissionMenu();
void setLocalPlayers(int count);
int beginLobbyUpdate(int mode);

void showCoopResults(void *data)
{
    Mission *state = (Mission *)data;
    switch (state->phase) {
    case 0:
        changeGameMode(11);
        releaseMissionScene(currentStage);
        screenEffects &= ~BlendModeMask;
        startFade(20, FromBlack);
        screenEffects |= FogOverride;
        prepareMissionMenu();
        setFog(4000, 5000, 0, 0, 0, 0, 1);
        screenEffects |= FogOverride;
        ++state->phase;
        break;
    case 1:
        switch (musicState()) {
        case MusicIdle:
            state->phase = 10;
            break;
        case MusicFading:
            state->phase = 10;
            break;
        case MusicPlaying:
        case MusicStopped:
            state->phase = 5;
            break;
        }
        break;
    case 5:
        if (closeMusic())
            state->phase = 10;
        break;
    case 10:
        if (musicState() != MusicIdle)
            break;
        if (onlineSessionActive()) {
            if (state->resultFlags & 16) {
                beginLobbyUpdate(1);
                state->phase = 300;
            } else if (state->resultFlags & 32) {
                if (sessionWasInterrupted()) {
                    setSessionInterruption(0);
                    returnToTitle(data);
                    state->update = updateSessionMenu;
                    state->phase = 11;
                    returningToLobby = 1;
                } else {
                    returnToTitle(data);
                    state->update = updateSessionMenu;
                    state->phase = 11;
                    returningToLobby = 1;
                    resumeLobby = 1;
                    gameFlags |= 0x1000000;
                }
            }
        } else {
            if (state->resultFlags & 8) {
                state->phase = 200;
            } else if (state->resultFlags & 16) {
                state->phase = 300;
            } else if (state->resultFlags & 32) {
                state->phase = 100;
            } else {
                state->phase = 100;
            }
        }
        break;
    case 100:
        returnToTitle(data);
        break;
    case 200:
        setupLoadout(0, 1);
        giveStartingItems(0);
        setupLoadout(1, 1);
        giveStartingItems(1);
        changeMissionProcess(data, loadMission);
        changeGameMode(2);
        break;
    case 300:
        resetMissionDisplay();
        stageSignals = 0;
        setupLoadout(0, 1);
        giveStartingItems(0);
        changeGameMode(7);
        resetMissionProcess(state);
        setLocalPlayers(2);
        setupLoadout(1, 1);
        giveStartingItems(1);
        state->update = selectMultiplayerCharacters;
        break;
    }
}
