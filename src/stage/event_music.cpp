#include "audio.h"
#include "linkage.h"
#include "mission_event.h"
#include "stage.h"
#include "stage_control.h"

DATA_SECTION signed char eventMusicAction = 0;
DATA_SECTION signed char eventMusicStep = 0;
DATA_SECTION unsigned short eventTrack = 0;
DATA_SECTION unsigned short defaultStageTrack = 0;
DATA_SECTION signed char eventOneShot = 0;
DATA_SECTION signed char queuedMusicAction = 0;
DATA_SECTION signed char queuedTrack = 0;
DATA_SECTION signed char queuedOneShot = 0;
DATA_SECTION signed char playingOneShot = 0;

void initEventMusic()
{
    resetMissionScript();
    switch (currentStage) {
    case 0: defaultStageTrack = 0; break;
    case 1: defaultStageTrack = 3; break;
    case 2: defaultStageTrack = 8; break;
    case 3: defaultStageTrack = 7; break;
    case 4: defaultStageTrack = 9; break;
    case 5: defaultStageTrack = 18; break;
    case 6: defaultStageTrack = 20; break;
    case 7: defaultStageTrack = 21; break;
    case 8: defaultStageTrack = 31; break;
    case 9: defaultStageTrack = 31; break;
    default: defaultStageTrack = 0;
    }
}

enum EventMusicAction { StopTrack = 1, ChangeTrack, CloseTrack };

void restoreStageMusic()
{
    eventMusicAction = ChangeTrack;
    eventMusicStep = 0;
    eventMusicStep = 0;
    eventTrack = defaultStageTrack;
}

// Requests stay pending while the stream is busy. Looping tracks fade
// on a normal stop or change, but a one-shot can be closed immediately.
void updateEventMusic()
{
    switch (eventMusicAction) {
    case StopTrack:
        switch (eventMusicStep) {
        case 0:
            switch (musicState()) {
            case MusicPlaying: case MusicStopped: eventMusicStep = 1; break;
            case MusicFading: eventMusicStep = 2; break;
            case MusicIdle: eventMusicAction = 0;
            }
            break;
        case 1:
            if (playingOneShot == 1) {
                if (!closeMusic())
                    return;
            } else {
                if (!fadeMusic(550))
                    return;
            }
            ++eventMusicStep;
            break;
        case 2:
            if (musicState() != MusicIdle)
                return;
            eventMusicAction = 0;
            break;
        }
        break;
    case ChangeTrack:
        switch (eventMusicStep) {
        case 0:
            switch (musicState()) {
            case MusicPlaying: case MusicStopped: ++eventMusicStep; break;
            case MusicFading: eventMusicStep = 2; break;
            case MusicIdle: eventMusicStep = 3;
            }
            break;
        case 1:
            if (playingOneShot == 1) {
                if (!closeMusic())
                    return;
            } else {
                if (!fadeMusic(550))
                    return;
            }
            ++eventMusicStep;
            break;
        case 2:
            if (musicState() == MusicIdle)
                ++eventMusicStep;
            break;
        case 3:
            if (!eventOneShot) {
                if (!loadLoopingMusic(eventTrack))
                    return;
                playingOneShot = 0;
            } else {
                if (!loadMusic(eventTrack))
                    return;
                playingOneShot = 1;
            }
            ++eventMusicStep;
            break;
        case 4:
            if (!playMusic(eventTrack))
                return;
            eventMusicAction = 0;
            break;
        }
        break;
    case CloseTrack:
        switch (eventMusicStep) {
        case 0:
            switch (musicState()) {
            case MusicPlaying: case MusicStopped: ++eventMusicStep; break;
            case MusicFading: eventMusicStep = 2; break;
            case MusicIdle: eventMusicAction = 0;
            }
            break;
        case 1:
            if (!closeMusic())
                return;
            ++eventMusicStep;
            break;
        case 2:
            if (musicState() != MusicIdle)
                break;
            eventMusicAction = 0;
        }
        break;
    }
    if (!eventMusicAction && queuedMusicAction) {
        eventMusicAction = queuedMusicAction;
        eventMusicStep = 0;
        eventOneShot = queuedOneShot;
        eventTrack = queuedTrack;
        queuedMusicAction = 0;
    }
}
