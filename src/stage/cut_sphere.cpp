#include "cut_actions.h"
#include "lens_flare.h"
#include "linkage.h"
#include "mission_event.h"
#include "sphere_glow.h"

DATA_SECTION FixedSphere *cutSphere = 0;

void startCutSphere()
{
    Vec4 center;
    switch (currentStage) {
    case 6:
        center.x = 420;
        center.y = -500;
        center.z = -74;
        center.w = 1;
        cutSphere = createFixedSphere(&center, 336, 0x40000080, 60);
        break;
    default:
        center.x = 1500;
        center.y = -1548;
        center.z = 0;
        center.w = 1;
        cutSphere = createFixedSphere(&center, 336, 0x40000080, 60);
    }
}

struct WindCocoon : Task {
    short remaining, cut;
};

void updateWindCocoon(void *data)
{
    WindCocoon *wind = (WindCocoon *)data;
    if ((stageSignals & EndStage) || wind->cut != eventCut || !(missionFlags & SceneRunning)) {
        cutSphere->alpha -= 50;
        destroyTask((Task *)data);
        return;
    }
    if (wind->remaining) {
        --wind->remaining;
        ++cutSphere->alpha;
    }
}

Task *createWindCocoon()
{
    if (!cutSphere)
        return 0;
    WindCocoon *wind = (WindCocoon *)createTask(updateWindCocoon, 23000,
                                                sizeof(WindCocoon), "PwCoc");
    if (wind) {
        wind->group = 17;
        wind->cut = eventCut;
        wind->remaining = 70;
        cutSphere->alpha -= 20;
    }
    return wind;
}

struct EyeFlare : Task {
    Vec4 position;
    float strength;
    short cut, phase;
};

void updateEyeFlare(void *data)
{
    EyeFlare *flare = (EyeFlare *)data;
    if ((stageSignals & EndStage) || flare->cut != eventCut || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    switch (flare->phase) {
    case 0:
        if (flare->strength < 1)
            flare->strength += 0.02f;
        else
            ++flare->phase;
        break;
    case 1:
        if (flare->strength > 0.05f)
            flare->strength -= 0.05f;
    }
    drawDirectionalEffect(8, flare->strength, &flare->position, 1);
}

Task *createEyeFlare(const Vec4 *position)
{
    EyeFlare *flare = (EyeFlare *)createTask(updateEyeFlare, 23000, sizeof(EyeFlare), "EyeFl");
    if (flare) {
        flare->group = 17;
        copyVector(&flare->position, position);
        flare->cut = eventCut;
        flare->strength = 0;
        flare->phase = 0;
    }
    return flare;
}

struct SpherePulse : Task {
    unsigned char rise;
    short fall, delay, phase, cut;
};

void updateSpherePulse(void *data)
{
    SpherePulse *pulse = (SpherePulse *)data;
    if ((stageSignals & EndStage) || pulse->cut != eventCut || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    switch (pulse->phase) {
    case 0:
        if (pulse->delay)
            --pulse->delay;
        else {
            pulse->rise = 0;
            pulse->fall = 40;
            ++pulse->phase;
        }
        break;
    case 1:
        if (pulse->rise < pulse->fall)
            pulse->rise += 1;
        else
            pulse->rise = (unsigned char)pulse->fall;
        cutSphere->alpha = pulse->rise + 48;
        if (pulse->fall)
            --pulse->fall;
        else {
            pulse->delay = 10;
            pulse->phase = 0;
        }
    }
}

Task *createPulse()
{
    SpherePulse *pulse = (SpherePulse *)createTask(updateSpherePulse, 23000,
                                                   sizeof(SpherePulse), "Pulse");
    if (pulse) {
        pulse->group = 17;
        pulse->fall = 15;
        pulse->delay = 0;
        pulse->phase = 0;
        pulse->cut = eventCut;
    }
    return pulse;
}
