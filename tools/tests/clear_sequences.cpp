// Included in clear_conditions.cpp to share real actor and event routines.
unsigned renderFrame;
unsigned short eventMask;
short enemyLayout;
GameProgress progress;
SaveBuffer gameSave;
static int fadeReady, fadeFrames, revivals, spawns, restored;
static CollisionBody *unregistered;

void unregisterActor(CollisionBody *actor) { unregistered = actor; }
void unregisterPlayer(int) { assert(false); }
short actorPauses() { return 0; }
int fadeComplete() { return fadeReady; }
void startFade(int frames, FadeMode mode)
{
    assert(mode == ToBlack || mode == FromBlack);
    fadeFrames = frames;
}
void reviveEnemy(Actor *actor)
{
    assert(actor == &partner);
    ++revivals;
}
void playActorAnimation(Actor *actor, int index, int rate)
{
    if (actor == &player) {
        assert(!index && !rate);
        return;
    }
    assert(actor == &partner && index == 0 && rate == 0 && revivals);
}
static int spawnRoundActor(int index);
static bool inRounds;
int spawnPlacedEnemy(int index)
{
    if (inRounds)
        return spawnRoundActor(index);
    assert(index == 14 + spawns);
    return ++spawns;
}
void restoreStageMusic() { ++restored; }

static void checkStage9()
{
    for (int branch : {0, 1}) {
        reset(clearStage9Layout0, 12);
        gameFlags = branch ? Timing50Hz : 0;
        progress.flags[0] = branch;
        stageActors.actors[1] = &partner;
        partner.lighting.modelId = 14;
        tick();
        target.stateFlags = TargetDefeated;
        eventRequests = 2;
        tick();
        assert(event.phase == 2 && removed == 1);
        tick();
        assert(event.phase == 2);
        missionFlags |= 2;
        tick();
        assert(event.phase == 3 && event.actor == &partner);
        for (int i = 0; i < (branch ? 1500 : 1800); ++i)
            tick();
        assert(event.phase == 3 && !event.secondCount && (partner.combatFlags & 2));
        tick();
        assert(event.phase == 4 && removed == 2 && !(partner.combatFlags & 2));
        missionFlags |= 2;
        tick();
        partner.stateFlags = TargetDefeated;
        tick();
        assert(stageEventFlags == 7);
        if (!branch) {
            assert(event.phase == 7 && removed == 3 && !revivals);
            continue;
        }
        tick();
        assert(event.phase == 10 && !revivals);
        fadeReady = 1;
        tick();
        assert(event.phase == 11 && revivals == 1 && !partner.stateFlags);
        assert((partner.combatFlags & 0x8000) && partner.alertState == 8);
        tick();
        assert(event.phase == 12 && removed == 3);
        blockActorEvents();
        partner.stateFlags |= TargetDefeated;
        tick();
        assert(event.phase == 13 && !fadeFrames);
        allowActorEvents();
        tick();
        assert(event.phase == 15 && removed == 4 && stageEventFlags == 15);
        assert(fadeFrames == 25 && areaFadeFrames == 25 && (player.flags & ActorInEvent));
    }
    gameFlags = 0;
    reset(clearStage9Layout1, 12);
    stageActors.actors[1] = &partner;
    partner.lighting.modelId = 13;
    tick();
    eventRequests = 2;
    target.health = 0;
    tick();
    assert(unregistered == &target && (target.flags & ActorDetached));
    missionFlags |= 2;
    tick();
    partner.health = 0;
    tick();
    assert(event.phase == 5 && removed == 2 && fadeFrames == 30 && areaFadeFrames == 30);
}

static void checkStage6()
{
    reset(clearStage6Layout0, 21);
    tick();
    assert(!event.phase);
    stageActors.actors[1] = &partner;
    partner.lighting.modelId = 18;
    partner.health = 1;
    tick();
    tick();
    assert(partner.health == 1);
    partner.health = 98.5f;
    for (renderFrame = 1; renderFrame < 4; ++renderFrame)
        tick();
    assert(partner.health == 98.5f);
    tick();
    assert(partner.health == 99.5f);
    renderFrame += 4;
    tick();
    assert(partner.health == 100);
    target.stateFlags = TargetDefeated;
    tick();
    assert(event.phase == 2 && unregistered == &partner);
    eventRequests = 2;
    stageActors.actors[0] = &extra;
    extra.lighting.modelId = 15;
    tick();
    assert(event.phase == 4 && event.actor == &extra && removed == 2);
    extra.stateFlags = TargetDefeated;
    tick();
    assert(stageEventFlags == 7 && event.phase == 5);
    tick();
    assert(event.phase == 6 && removed == 3);
}

static void checkClearSequences()
{
    checkStage9();
    checkStage6();
    for (int layout : {0, 1, 2}) {
        reset(clearStage0Layout1, 11);
        enemyLayout = layout;
        stageActors.actors[1] = &partner;
        partner.lighting.modelId = 3;
        stageActors.actors[30] = &extra;
        stageActors.actors[31] = &decoy;
        target.health = 74;
        eventRequests = 2;
        tick();
        assert(event.phase == 2 && extra.removeRequested && decoy.removeRequested == (layout == 0));
        assert(target.flags & ActorDetached);
        partner.health = 0;
        tick();
        assert(event.phase == 3 && stageEventFlags == 7);
    }

    reset(clearStage0Layout2, 0);
    ActorType other = type;
    other.character = 41;
    type.character = 30;
    stageActors.actors[0] = nullptr;
    stageActors.actors[1] = &partner;
    partner.type = &other;
    partner.stateFlags = TargetDefeated;
    eventRequests = 2;
    tick();
    assert(event.phase == 2 && removed == 1 && partner.update == updateEventPlayer);
    target.stateFlags = TargetDefeated;
    tick();
    assert(removed == 2 && event.phase == 3);

    reset(clearStage2Layout0, 0);
    stageActors.actors[8] = &target;
    stageActors.actors[13] = &extra;
    target.flags = ActorReady;
    target.health = 0;
    tick();
    assert(event.phase == 99 && player.requests == 0x401 && !spawns);
    event.phase = 0;
    stageEventIndex = 2;
    tick();
    assert(event.phase == 2 && target.removeRequested && extra.removeRequested && spawns == 16);
    tick();
    assert(!recorded);
    stageEventFlags |= 1;
    tick();
    assert(recorded == 1);

    reset(clearStage3Layout0, 0);
    target.actorIndex = 1;
    stageActors.actors[1] = &partner;
    target.enemyId = partner.enemyId = 58;
    target.enemyMode = partner.enemyMode = 1;
    target.health = partner.health = 0;
    target.flags = partner.flags = ActorReady;
    tick();
    assert(!stageActors.hitFlags && stageEventFlags == 15);
    target.stateFlags = TargetDefeated;
    tick();
    assert(event.phase == 1 && stageActors.hitFlags == 1);
    target.alertState = 16;
    tick();
    tick();
    tick();
    assert(restored == 1 && stageEventFlags == 14 && event.phase == 4);
    stageActors.actors[0] = &extra;
    extra.actorIndex = 6;
    target.actorIndex = 2;
    partner.actorIndex = 5;
    tick();
    tick();
    assert(event.phase == 6 && stageEventFlags == 8 && !recorded);
    extra.health = 0;
    tick();
    assert(recorded == 1 && !stageEventFlags);

    reset(clearStage3Layout1, 23);
    eventRequests = 2;
    tick();
    assert(event.phase == 2 && !stageEventFlags && !target.alertState);
    target.health = 0;
    tick();
    assert(event.phase == 3 && stageEventFlags == 2 && !recorded);
    stageEventFlags |= 4;
    tick();
    assert(recorded == 1);

    reset(clearStage4Layout0, 16);
    target.enemyId = 8;
    partner.enemyId = 9;
    partner.lighting.modelId = 17;
    stageActors.actors[1] = &partner;
    target.stateFlags = partner.stateFlags = TargetDefeated;
    eventRequests = 2;
    eventMask = 0x3456;
    tick();
    tick();
    assert(event.phase == 1 && event.firstCount == 17 && removed == 1);
    missionFlags |= 2;
    tick();
    tick();
    tick();
    assert(event.phase == 5 && removed == 2 && eventMask == 0x3456);
}
