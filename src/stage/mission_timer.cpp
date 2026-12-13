#include "debug_text.h"
#include "enemy.h"
#include "linkage.h"
#include "mission.h"

extern "C" int sprintf(char *out, const char *format, ...);

DATA_SECTION unsigned timeLimitFlags = 0;
DATA_SECTION MissionTimer *missionTimer = 0;
void updateMissionTimer(void *data);

void startMissionTimer(unsigned short idleSeconds, unsigned short limitSeconds)
{
    MissionTimer *clock = (MissionTimer *)createTask(updateMissionTimer, 32000, sizeof(MissionTimer), "TIman");
    clock->idleFrames = idleSeconds * 60;
    clock->limitFrames = limitSeconds * 60;
    clock->start = getTimer(MissionFrames);
    clock->lastInput = clock->start;
    timeLimitFlags = 0;
    missionTimer = clock;
}

void updateMissionTimer(void *data)
{
    MissionTimer *clock = (MissionTimer *)data;
    unsigned elapsed;
    if (getGameMode() == 12) {
        clock->update = 0;
        return;
    }

    // The retail code subtracts the current frame from the saved one and
    // only negates zero. Both limits are disabled at normal startup.
    if (clock->idleFrames) {
        if (rightStickMoved[0] || rightStickMoved[1] || stickSpeed[0] || stickSpeed[1] ||
            heldButtons[0] || heldButtons[1]) {
            clock->lastInput = getTimer(MissionFrames);
        } else {
            int delta = clock->lastInput - getTimer(MissionFrames);
            if (!delta)
                delta *= -1;
            elapsed = delta;
            if (elapsed >= clock->idleFrames) {
                changeGameMode(12);
                clock->update = 0;
                return;
            }
        }
    }
    if (clock->limitFrames) {
        int delta = clock->start - getTimer(MissionFrames);
        if (!delta)
            delta *= -1;
        elapsed = delta;
        if (elapsed >= clock->limitFrames) {
            timeLimitFlags = 0x80;
            clock->update = 0;
            return;
        }
        if (getGameMode() == InMission) {
            unsigned seconds = (clock->limitFrames - elapsed) / 60;
            if (seconds < 60) {
                sprintf(debugText, "%02d", seconds);
                drawColoredText(304, 8, debugText, 0, seconds < 10 ? 0x40000080 : 0x40808080);
            }
        }
    }
}

void stopMissionTimer()
{
    destroyTask(missionTimer);
}
