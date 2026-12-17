#include "clear_conditions.h"
#include "body_list.h"
#include "enemy.h"
#include "enemy_data.h"
#include "fade.h"
#include "model_draw.h"
#include "save.h"
#include "item_manager.h"
#include "mission_event.h"
#include "player_frame.h"
#include "results.h"
#include "screen.h"
#include "stage.h"
#include "stage_transition.h"
#include <cassert>
#include <initializer_list>

static Actor player, target, decoy, partner, extra;
static ClearEvent event;
static ActorType type;
static int recorded, removed;
static void idle(Actor *) {}
static ActorAction actions[] = {idle};
Actor *playerActors[2];
StageActors stageActors;
unsigned gameFlags, missionFlags;
unsigned short eventRequests, stageEventFlags;

void updateEventPlayer(void *) {}
void recordMissionTime(int index)
{
    assert(index == 1);
    ++recorded;
}
void removeItemsByModel(unsigned char id)
{
    assert(id == 71);
    if (!removed && target.update == updateEventPlayer)
        assert(!target.eventPhase);
    ++removed;
}

typedef void (*Condition)(ClearEvent *);

static void reset(Condition callback, int model)
{
    event = {};
    event.callback = callback;
    clearEvent = &event;
    stageActors = {};
    controlLocks = eventBlockers = stageEventIndex = 0;
    decoy = {};
    stageActors.count = 3;
    stageActors.actors[0] = &decoy;
    stageActors.actors[2] = &target;
    player = {};
    player.playerIndex = 1;
    player.health = 1;
    playerActors[0] = &player;
    target = {};
    type.actions = actions;
    type.appearance = 71;
    target.type = &type;
    target.action = 5;
    target.phase = target.phaseFrame = target.eventPhase = 9;
    target.lighting.modelId = model;
    target.playerIndex = 2;
    target.health = target.maxHealth = 100;
    extra = partner = target;
    missionFlags = 0x12;
    stageEventFlags = 4;
    eventRequests = 0;
    removed = recorded = 0;
}

static void tick()
{
    updateClearEvent(&event);
}

static void findTarget(Condition callback, int model)
{
    reset(callback, model);
    playerActors[0] = nullptr;
    tick();
    playerActors[0] = &player;
    player.health = 0.99f;
    tick();
    player.health = 1;
    missionFlags = 0x10;
    tick();
    missionFlags |= 2;
    --stageActors.count;
    tick();
    assert(!event.phase && !event.actor && !target.alertState);
    ++stageActors.count;
    tick();
    assert(event.phase == 1 && event.actor == &target && target.alertState == 8);
    assert(!decoy.alertState);
}

static void checkTransition(int phase)
{
    tick();
    assert(event.phase == phase && !removed && target.action == 5);
    eventRequests = 2;
    tick();
    assert(event.phase == phase + 1 && target.updateAction == idle);
    assert(target.previousAction == 5 && !target.action && !target.phase && !target.phaseFrame);
    assert(removed == 1 && missionFlags == 0x10);
    tick();
    assert(removed == 1 && !recorded);
}

#include "clear_sequences.cpp"
#include "clear_waves.cpp"
#include "clear_setup.cpp"
#include "clear_versus.cpp"
#include "stage_lesson.cpp"
#include "clear_coop.cpp"
#include "coop_rounds.cpp"

int main()
{
    checkClearSequences();
    checkClearTimer();
    checkClearWaves();
    checkClearSetup();
    checkExtraStages();
    checkVersus();
    checkLessons();
    checkCoop();
    checkGuest();
    checkRounds();
    for (auto test : {clearStage8Layout1, clearStage8Layout0, clearStage4Layout1, clearStage6Layout1,
                      clearStage2Layout2}) {
        int model = test == clearStage8Layout1 ? 15 : test == clearStage8Layout0 ? 17 :
                    test == clearStage4Layout1 ? 21 : test == clearStage6Layout1 ? 18 : 3;
        findTarget(test, model);
        if (model == 18) {
            target.health = 0;
            tick();
            assert(event.phase == 1 && stageEventFlags == 4);
            target.flags = ActorReady;
            tick();
            assert(event.phase == 2);
        }
        target.health = model == 3 ? 40 : 1;
        tick();
        assert(stageEventFlags == 4);
        target.health -= 0.01f;
        tick();
        assert(stageEventFlags == 5);
        checkTransition(model == 18 ? 2 : 1);
    }
    for (int model : {18, 19, 31}) {
        findTarget(model == 18 ? clearStage6Layout2 : model == 19 ? clearStage7Layout0 : clearStage17, model);
        target.health = 0;
        tick();
        assert(event.phase == 1 && stageEventFlags == 4);
        target.stateFlags = 0x8000;
        tick();
        assert(stageEventFlags == (model == 19 ? 6 : 5));
        assert(missionFlags == (model == 19 ? 0x10u : 0x12u));
        checkTransition(model == 18 ? 1 : 2);
    }
    for (int rate : {50, 60}) {
        gameFlags = rate == 50 ? Timing50Hz : 0;
        for (int model : {7, 30, 25, 27}) {
            findTarget(model == 7 ? clearStage1Layout0 : model == 30 ? clearStage1Layout1 :
                       model == 25 ? clearStage2Layout1 : clearStage5Layout1, model);
            tick();
            assert(!recorded && !player.requests);
            target.stateFlags = 0x8000;
            tick();
            assert(recorded == 1 && event.phase == 2);
            assert(event.firstCount == (model == 27 ? 0 : rate));
            if (model == 30) {
                for (int i = 0; i < rate; ++i)
                    tick();
                assert(!player.requests && !event.firstCount);
            }
            tick();
            assert(recorded == 1 && player.requests == (model == 7 ? 0 : 2));
            assert(stageEventFlags == (model == 7 ? 68 : 4));
        }
    }
    for (auto test : {clearStage4Layout2, clearStage5Layout2}) {
        reset(test, 0);
        ClearZone zone = {-1, 1, -2, 2, -3, 3, 16};
        event.zone = &zone;
        player.bag.size = 1;
        player.bag.slots[0].item = 49;
        player.bag.slots[0].count = 1;
        for (int sign : {-1, 1}) {
            player.position.x = sign;
            tick();
            player.position.x = 0;
            player.position.y = sign * 2;
            tick();
            player.position.y = 0;
            player.position.z = sign * 3;
            tick();
            player.position.z = 0;
        }
        if (test == clearStage4Layout2) {
            player.bag.slots[0].count = 0;
            tick();
            player.bag.slots[0].count = 1;
        }
        assert(!event.phase);
        tick();
        assert(event.phase == 1 && !recorded);
        player.position.x = 10;
        tick();
        tick();
        assert(recorded == 1 && player.requests == (test == clearStage4Layout2 ? 16 : 2));
    }
    reset(clearStage3Layout2, 0);
    tick();
    assert(!event.phase && !recorded && !player.requests);
}
