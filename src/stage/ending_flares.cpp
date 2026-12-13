#include "cut_actions.h"
#include "lens_flare.h"
#include "mission_event.h"
#include "screen.h"

struct TimedFlare : Task {
    int frame;
    short event, cut;
};

struct EndingFlare : Task {
    short event, cut;
};

void drawEnding00Flare(void *data)
{
    TimedFlare *flare = (TimedFlare *)data;
    if ((stageSignals & EndStage) || flare->event != stageEventIndex ||
        flare->cut != eventCut || (missionFlags & WaitForSceneData)) {
        destroyTask(flare);
        return;
    }
    Vec4 angles;
    angles.x = -0.30874875f;
    angles.y = -1.7802358f;
    angles.z = 0;
    angles.w = 1;
    if (flare->frame < 4 || flare->frame > 19)
        drawDirectionalEffect(2, 1, &angles, 0);
}

void updateEnding00Flare(void *data)
{
    TimedFlare *flare = (TimedFlare *)data;
    ++flare->frame;
    drawEnding00Flare(data);
}

#define START_TIMED_FLARE(name, updateFn, drawFn) \
    TimedFlare *flare = (TimedFlare *)createTask(updateFn, 23001, sizeof(TimedFlare), name); \
    flare->alternate = drawFn; \
    flare->group = 17; \
    flare->event = stageEventIndex; \
    flare->cut = eventCut; \
    flare->frame = 0

void createEnding00aLensFlare()
{
    START_TIMED_FLARE("Ending00aLensFlare", updateEnding00Flare, drawEnding00Flare);
}

void createEnding00bLensFlare()
{
    START_TIMED_FLARE("Ending00bLensFlare", updateEnding00Flare, drawEnding00Flare);
}

void drawEnding01aFlare(void *data)
{
    TimedFlare *flare = (TimedFlare *)data;
    Vec4 early, end;
    float strength;
    int age;
    early.x = -2.7750876f;
    early.y = -1.1103512f;
    early.z = 0;
    early.w = 1;
    end.x = 2250;
    end.y = -1870;
    end.z = -7560;
    end.w = 1;
    if ((stageSignals & EndStage) || flare->event != stageEventIndex ||
        (missionFlags & WaitForSceneData)) {
        destroyTask(flare);
        return;
    }
    if (eventCut == 2 || eventCut == 3 || eventCut == 6 || eventCut == 11) {
        drawDirectionalEffect(3, 1, &early, 0);
    } else if (eventCut == 12 && eventFrame > 250) {
        if (eventFrame < 340) {
            drawDirectionalEffect(4, 1, &end, 1);
        } else {
            age = eventFrame - 340;
            if (age < 10)
                strength = 1 - age * 0.1f;
            else
                strength = 0;
            // The 01a ending calculates the fade but still passes full strength.
            drawDirectionalEffect(4, 1, &end, 1);
        }
    }
}

void updateEnding01aFlare(void *data)
{
    TimedFlare *flare = (TimedFlare *)data;
    ++flare->frame;
    drawEnding01aFlare(data);
}

void createEnding01aLensFlare()
{
    START_TIMED_FLARE("Ending01aLensFlare", updateEnding01aFlare, drawEnding01aFlare);
}

void drawEnding01bFlare(void *data)
{
    EndingFlare *flare = (EndingFlare *)data;
    Vec4 early, end;
    float strength;
    int age;
    early.x = 1100;
    early.y = -4150;
    early.z = -12000;
    early.w = 1;
    end.x = 700;
    end.y = -3700;
    end.z = -12600;
    end.w = 1;
    if ((stageSignals & EndStage) || flare->event != stageEventIndex ||
        (missionFlags & WaitForSceneData)) {
        destroyTask(flare);
        return;
    }
    if (eventCut == 6) {
        drawDirectionalEffect(5, 1, &early, 1);
    } else if (eventCut == 24 && eventFrame > 100) {
        if (eventFrame < 330) {
            drawDirectionalEffect(5, 1, &end, 1);
        } else {
            age = eventFrame - 330;
            if (age < 10)
                strength = 1 - age * 0.1f;
            else
                strength = 0;
            drawDirectionalEffect(5, strength, &end, 1);
        }
    }
}

void updateEnding01bFlare(void *data)
{
    EndingFlare *flare = (EndingFlare *)data;
    drawEnding01bFlare(data);
}

void createEnding01bLensFlare()
{
    EndingFlare *flare = (EndingFlare *)createTask(updateEnding01bFlare, 23001,
                                                  sizeof(EndingFlare), "Ending01bLensFlare");
    flare->alternate = drawEnding01bFlare;
    flare->group = 17;
    flare->event = stageEventIndex;
    flare->cut = eventCut;
}
