#include "controller.h"
#include "stage_props.h"

short currentStage;
unsigned short stageLayout;
static int online, host;
int onlineSessionActive() { return online; }
int isSessionHost() { return host; }

// The selector does not run these callbacks. Check which ones it installs.
void clearVersus(ClearEvent *) { assert(false); }
void drawVersusTimer(void *) { assert(false); }
void clearStage16(ClearEvent *) { assert(false); }
void clearStage28(ClearEvent *) { assert(false); }
void clearStage20(ClearEvent *) { assert(false); }
void clearStage21(ClearEvent *) { assert(false); }
void clearStage22(ClearEvent *) { assert(false); }
void clearStage23(ClearEvent *) { assert(false); }
void clearStage24(ClearEvent *) { assert(false); }
void clearStage25(ClearEvent *) { assert(false); }
void drawStage20Status(void *) { assert(false); }
void drawStage22Status(void *) { assert(false); }
void drawStage23Status(void *) { assert(false); }
void clearGuest(ClearEvent *) { assert(false); }
void clearStage21Guest(ClearEvent *) { assert(false); }

static void checkClearSetup()
{
    gameFlags = 0;
    for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
        for (currentStage = 0; currentStage <= 30; ++currentStage) {
            if (currentStage >= 20 && currentStage <= 25)
                continue;
            clearEventFinished = 1;
            controlLocks = 0;
            timeLimitFlags = 0x80;
            assert(createClearEvent() == &event && event.update == updateClearEvent);
            assert(clearEvent == &event && !clearEventFinished && !timeLimitFlags);
            assert(!event.phase && !event.timeLeft && !event.enabled);
            if (currentStage >= 10 && currentStage <= 15) {
                assert(event.callback == clearVersus && event.alternate == drawVersusTimer);
                assert(event.group == 3 && controlLocks == 7);
            } else if (currentStage == 7 && stageLayout == 1) {
                assert(event.callback == clearStage7Layout1 && event.alternate == drawStage7Timer);
            } else {
                assert(!event.alternate && !controlLocks);
            }
            if (currentStage == 4 && stageLayout == 2) {
                assert(event.callback == clearStage4Layout2 && event.zone->action == 2);
                assert(event.zone->minX == 12700 && event.zone->maxZ == -6170);
            }
            if (currentStage == 18 || currentStage == 19 || currentStage == 27)
                assert(!event.callback);
            if (currentStage == 30 && stageLayout == 2)
                assert(event.callback == clearStage30Layout2);
        }
    }

    stageLayout = 0;
    gameFlags = SplitScreen;
    Condition local[] = {clearStage20, clearStage21, clearStage22, clearStage23, clearStage24, clearStage25};
    TaskCallback draw[] = {drawStage20Status, nullptr, drawStage22Status, drawStage23Status, nullptr, nullptr};
    for (int side = 0; side < 3; ++side) {
        online = side != 0;
        host = side == 1;
        for (currentStage = 20; currentStage <= 25; ++currentStage) {
            createClearEvent();
            int index = currentStage - 20;
            assert(event.callback == (side == 2 ? (index == 1 ? clearStage21Guest : clearGuest) : local[index]));
            assert(event.alternate == draw[index] && !event.zone);
        }
    }
    gameFlags = online = host = 0;
}

static void checkExtraStages()
{
    for (auto test : {clearStage29Layout0, clearStage29Layout1, clearStage30Layout1}) {
        bool defeat = test == clearStage29Layout0;
        int first = defeat ? 2 : test == clearStage29Layout1 ? 4 : 5;
        int slots = defeat ? 14 : test == clearStage29Layout1 ? 13 : 17;
        reset(test, test == clearStage30Layout1 ? 20 : 102);
        stageActors.actors[first + slots - 1] = &extra;
        stageActors.actors[first + slots] = &partner;
        stageActors.nearbyEnemies[0][2] = &decoy;
        tick();
        assert(event.phase == 1 && extra.removeRequested && !partner.removeRequested);
        assert(!stageActors.nearbyEnemies[0][2]);
        tick();
        tick();
        assert(event.phase == 2);
        target.flags = ActorReady;
        tick();
        target.maxHealth = 90;
        target.health = defeat ? 0 : 30;
        eventRequests = 2;
        tick();
        assert(event.phase == 3 && !removed);
        target.stateFlags = defeat ? TargetDefeated : 0;
        target.health = 29.99f;
        tick();
        assert(removed == 1 && event.phase == 4);
    }
    reset(clearStage29Layout2, 103);
    stageActors.actors[16] = &extra;
    extra.flags = ActorActive;
    extra.health = 0;
    type.character = 111;
    tick();
    assert(!event.phase);
    type.character = 3;
    extra.lastAttacker = &partner;
    partner.category = 5;
    tick();
    assert(!event.phase);
    partner.category = 10001;
    tick();
    assert(event.phase == 99 && (player.requests & 1));
    event.phase = 0;
    stageEventIndex = 1;
    target.lighting.renderFlags = 0x80000008;
    target.flags = ActorReady;
    tick();
    tick();
    tick();
    assert(event.phase == 4 && extra.removeRequested && target.lighting.renderFlags == 8);
    target.stateFlags = TargetDefeated;
    eventRequests = 2;
    tick();
    assert(removed == 1);

    reset(clearStage30Layout0, 0);
    type.appearance = 3;
    decoy = partner;
    stageActors.actors[1] = &partner;
    tick();
    assert(!event.phase);
    target.health = 0;
    tick();
    tick();
    assert(event.phase == 1 && !controlLocks);
    target.stateFlags = TargetDefeated;
    blockActorEvents();
    tick();
    assert(event.phase == 1);
    allowActorEvents();
    tick();
    assert(event.phase == 2 && controlLocks == 9 && fadeFrames == 30);
    fadeReady = 0;
    tick();
    assert(!recorded);
    fadeReady = 1;
    tick();
    assert(recorded == 1 && player.requests == 2);

    reset(clearStage30Layout2, 0);
    target.actorIndex = 1;
    partner.actorIndex = 2;
    extra.actorIndex = 3;
    stageActors.actors[0] = &extra;
    stageActors.actors[1] = &partner;
    tick();
    assert(event.phase == 2 && target.alertState == 8 && partner.alertState == 8 && extra.alertState == 8);
    tick();
    target.health = partner.health = 0;
    tick();
    assert(!recorded);
    extra.health = 0;
    eventRequests = 2;
    tick();
    assert(recorded == 1 && event.phase == 4 && removed == 1 && target.update == updateEventPlayer);
}
