#include "clear_conditions.h"
#include "enemy.h"
#include "linkage.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"
#include "vanish.h"

struct WaveEntry {
    short character, unused;
};

DATA_SECTION WaveEntry stage5Wave[] = {
    {57, 34}, {57, 34}, {58, 35}, {57, 34}, {61, 37},
    {57, 34}, {61, 37}, {58, 35}, {61, 37}, {0, 0}
};

DATA_SECTION Vec4 stage5WavePoints[] = {
    {6120, -1195, -4500, 1}, {5300, -1197, -4400, 1},
    {5230, -1198, -3740, 1}, {6020, -1197, -3780, 1},
    {5700, -1196, -4600, 1}, {5600, -1198, -3670, 1}
};

void updateWaveLight(void *data)
{
    WaveLight *glow = (WaveLight *)data;
    if ((stageSignals & 1) || (glow->actor->stateFlags & TargetDefeated)) {
        glow->actor->lighting.lightScale.x = glow->actor->lighting.lightScale.y =
            glow->actor->lighting.lightScale.z = 128.0f;
        *glow->active = *glow->active - 1;
        destroyTask(glow);
        return;
    }
    if (++glow->elapsed > (gameFlags & Timing50Hz ? 50 : 60)) {
        glow->actor->lighting.lightScale.x += 128.0f / (gameFlags & Timing50Hz ? 33 : 40);
        if (glow->actor->lighting.lightScale.x > 128.0f)
            glow->actor->lighting.lightScale.x = 128.0f;
        glow->actor->lighting.lightScale.y = glow->actor->lighting.lightScale.z =
            glow->actor->lighting.lightScale.x;
        glow->elapsed = gameFlags & Timing50Hz ? 50 : 60;
    }
}

#define WATCH_WAVE_MEMBER()                                                        \
    glow = (WaveLight *)createTask(updateWaveLight, 9100, sizeof(WaveLight), "ST05PE"); \
    glow->actor = member;                                                         \
    glow->elapsed = 0;                                                            \
    glow->active = &event->activeEnemies

void clearStage5Layout0(ClearEvent *event)
{
    Actor *hero = 0, *member = 0;
    WaveEntry *entry = 0;
    WaveLight *glow = 0;
    int slot, selected;
    if (!clearPlayerAlive())
        return;
    hero = playerActors[0];
    switch (event->phase) {
    case 0:
        if (!(missionFlags & 2))
            break;
        event->activeEnemies = 0;
        event->lastSpawn = -1;
        slot = 0;
        do {
            member = stageActors.actors[slot + 5];
            setActorAction(member, 0);
            setActorBehavior(member, 0);
            member->combatFlags |= 0x80008000;
            member->alertState = 8;
            WATCH_WAVE_MEMBER();
            ++event->activeEnemies;
        } while (++slot < 2);
        ++event->phase;
        break;
    case 1:
        if (event->waveIndex < 9) {
            if (!event->spawnStep && event->activeEnemies < 4)
                event->spawnStep = 1;
        } else {
            ++event->phase;
            break;
        }
        switch (event->spawnStep) {
        case 1:
            entry = &stage5Wave[event->waveIndex];
            // The mask picks 0, 1, 4 or 5. On a repeat, a nonnegative
            // predecessor is used without changing the remembered point.
            selected = randomInt() & 5;
        checkPoint:
            if (event->lastSpawn != selected)
                event->lastSpawn = selected;
            else if (--selected < 0) {
                selected = 5;
                goto checkPoint;
            }
            spawnEnemy(entry->character, 62, 0, &stage5WavePoints[selected]);
            event->second = stageActors.actors[stageActors.count - 1];
            ++event->spawnStep;
            break;
        case 2:
            member = event->second;
            if (!(member->flags & ActorReady))
                break;
            ++event->spawnStep;
            break;
        case 3:
            member = event->second;
            setActorAction(member, 0);
            setActorBehavior(member, 0);
            member->combatFlags |= 0x80008000;
            member->alertState = 8;
            member->enemyFlags = 7;
            member->lighting.lightScale.x = member->lighting.lightScale.y =
                member->lighting.lightScale.z = 0;
            WATCH_WAVE_MEMBER();
            createDarkSpout(&member->position);
            ++event->activeEnemies;
            event->spawnStep = 0;
            ++event->waveIndex;
        }
        break;
    case 2:
        if (!event->activeEnemies) {
            stageEventFlags |= 1;
            missionFlags &= ~2;
            restoreStageMusic();
            ++event->phase;
        }
    }
}
