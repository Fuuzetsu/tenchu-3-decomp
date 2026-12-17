#include "online_lobby.h"
#include "audio.h"
#include "controller.h"
#include "fade.h"
#include "game_state.h"
#include "input.h"
#include "linkage.h"
#include "mission.h"
#include "texture_cache.h"

// Only the transition into character selection writes this flag.
DATA_SECTION int unused478c = 0;

void updateSessionMenu(void *data)
{
    Mission *process = (Mission *)data;
    int music;
    switch (process->phase) {
    case 0:
        process->menuChoice = 0;
    case 1:
        onlinePort = playerPort[0];
        ++process->phase;
        break;
    case 2:
        process->phase = 10;
        break;
    case 10:
        process->menuChoice = 0;
        openLobby(&process->menuChoice);
        ++process->phase;
        break;
    case 11:
        switch (process->menuChoice) {
        case 1000:
            process->phase = 100;
            break;
        case 100:
            process->phase = 110;
            break;
        case 10:
            process->phase = 20;
        }
        break;
    case 12:
        lastMessageTime = sessionMilliseconds();
        heartbeatTimer.restart();
        unused478c = 1;
        onlineEnabled = 1;
        sessionConnected = 1;
        cableConnected = 1;
        resetSessionFrames();
        if (sessionMode == 0)
            setNextMode(2);
        else if (sessionMode == 1)
            setNextMode(3);
        resetMissionProcess(process);
        process->update = selectMultiplayerCharacters;
        break;
    case 20:
        process->phase = 21;
    case 21:
        music = musicState();
        if (music == MusicPlaying) {
            process->phase = 22;
        } else {
            if (music == MusicStopped)
                process->phase = 26;
            break;
        }
        break;
    case 22:
        if (fadeMusic(550)) {
            startFade(30, ToBlack);
            process->phase = 23;
        }
        break;
    case 23:
        if (fadeComplete())
            process->phase = 24;
        break;
    case 24:
        music = musicState();
        if (music == MusicStopped) {
            process->phase = 25;
            break;
        }
        if (music == MusicIdle)
            process->phase = 28;
        break;
    case 25:
        if (closeMusic())
            process->phase = 28;
        break;
    case 26:
        if (closeMusic()) {
            startFade(30, ToBlack);
            process->phase = 27;
        }
        break;
    case 27:
        if (fadeComplete())
            process->phase = 28;
        break;
    case 28:
        process->phase = 12;
        break;
    case 100:
        if (musicState() != MusicIdle)
            break;
        returnToTitle(data);
        break;
    case 110:
        if (musicState() != MusicIdle)
            break;
        process->phase = 0;
    }
}

LobbyTask *openLobby(unsigned *result)
{
    LobbyTask *task = (LobbyTask *)createTask(loadLobby, 30000, sizeof(LobbyTask), "LMain");
    task->result = result;
    task->phase = 0;
    return task;
}

void loadLobby(void *data)
{
    LobbyTask *current = (LobbyTask *)data;
    switch (current->phase) {
    case 0:
        changeGameMode(TitleScreen);
        finishFade(ToBlack);
        ++current->phase;
        break;
    case 1:
        if (!textureCache.loadGroup("live_E.con", 0x200000))
            break;
        ++current->phase;
        break;
    case 2:
        current->unusedNotification = 0;
        current->notification = 0;
        current->title = -1;
        current->friendMenuOpen = 0;
        current->leaving = 0;
        holdFade = 0;
        current->ready = 0;
        current->notificationTimer.reset();
    case 3:
        startFade(15, FromBlack);
        gameFlags &= ~0x01800000;
        current->phase = 0;
        current->update = runLobby;
    }
}
