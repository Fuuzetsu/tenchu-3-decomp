#include "actor_events.h"
#include "audio.h"
#include "body_list.h"
#include "fire_breath.h"
#include "gatotu.h"
#include "guard_dialogue.h"
#include "kim_to.h"
#include "poison_effect.h"
#include "screen.h"
#include "siki_trail.h"
#include <cassert>

ActorType *actorTypes[114];
Actor *playerActors[2];
StageActors stageActors;
EnemyResponses enemyResponses[77];
unsigned renderFrame, controlLocks, gameFlags, missionFlags;
short currentStage;
unsigned short stageLayout;
static ActorType firstType, secondType;
static Actor first, second, player;
static ActorAnimation clips[240];
static int randomValue, scenery, fallen, cueCount, frame, changes, exitCode;
static int cues[4], times[4], clipsPlayed, modelCalls;
static CollisionBody *speakers[4], *removed;

int randomBelow(int limit)
{
    assert(randomValue >= 0 && randomValue < limit);
    return randomValue;
}
int randomInt() { return randomValue; }

void playActorSound(unsigned short sound, CollisionBody *actor)
{
    assert(cueCount < 4);
    times[cueCount] = frame;
    speakers[cueCount] = actor;
    cues[cueCount++] = sound;
}

void playActorAnimation(Actor *actor, int clip, int)
{
    ++clipsPlayed;
    actor->animation = clip;
    actor->flags &= ~AnimationEnded;
}

void playModelChannel(ModelLighting *, int, int, int) { ++modelCalls; }
int sceneryEventIndex() { return scenery; }
int findNearbyFallen(Vec4 *, Actor *) { return fallen; }
int eventEligibility(Actor *actor) { return actor->phase; }
void setAttachmentVisibility(ModelLighting *, int visible, int alternate)
{
    assert(visible == 1 && alternate == 0);
    ++changes;
}

void setModelEffect(ModelLighting *, short a, short b) { assert(!a && !b); exitCode = 25; }
void stopKimTo(KimTo *) { exitCode = 29; }
void limitMusicVolume(unsigned short left, unsigned short right)
{
    assert(left == 0x3fff && right == left);
    exitCode = 33;
}
void cancelGatotu(int index) { assert(index == 1); exitCode = 36; }
void unregisterActor(CollisionBody *body) { removed = body; }
void stopPoison(PoisonCloud *) { exitCode = 43; }
void cancelFireBreath(Actor *) { exitCode = 61; }
void retractSikiTrail(SikiTrail *) { exitCode = 63; }

unsigned returnToRoutePoint(Actor *) { return 10; }
unsigned investigateFallen(Actor *) { return 11; }
unsigned investigateObject(Actor *) { return 12; }
unsigned followEnemyTarget(Actor *) { return 13; }
unsigned reactToItemEffect(Actor *) { return 14; }
unsigned reactToLight(Actor *) { return 15; }
unsigned playEnemyScript(Actor *) { return 16; }

static void reset(int id = 70)
{
    first = {};
    second = {};
    player = {};
    firstType = {};
    secondType = {};
    stageActors = {};
    first.type = &firstType;
    second.type = &secondType;
    firstType.character = 46;
    secondType.character = 48;
    actorTypes[46] = &firstType;
    actorTypes[48] = &secondType;
    first.animations = second.animations = clips;
    first.enemyId = second.enemyId = id;
    first.enemyTarget = second.enemyTarget = &player;
    first.targetDistance = second.targetDistance = 1000;
    second.enemyVariant = 1;
    second.position.x = 100;
    playerActors[0] = &player;
    playerActors[1] = 0;
    stageActors.alertLevel = 1;
    stageActors.count = 2;
    stageActors.actors[0] = &first;
    stageActors.actors[1] = &second;
    currentStage = stageLayout = gameFlags = missionFlags = controlLocks = 0;
    randomValue = scenery = fallen = cueCount = frame = changes = exitCode = 0;
    renderFrame = 1;
    clipsPlayed = modelCalls = 0;
    removed = 0;
}

static void dialogueTiming()
{
    int stages[2][6] = {{3, 2, 4, 0, 29, 30}, {1, 3, 0, 4, 29, 30}};
    for (int layout = 0; layout < 2; ++layout) {
        for (int index = 0; index < 6; ++index) {
            for (int hz = 50; hz <= 60; hz += 10) {
                reset();
                if (hz == 50)
                    gameFlags = Timing50Hz;
                currentStage = stages[layout][index];
                stageLayout = layout;
                if (currentStage == 30 && !layout) {
                    firstType.character = 56;
                    secondType.character = 55;
                }
                assert(guardDialogueIndex() == index);
                GuardDialogue &line = guardDialogues[layout][index];
                for (frame = 0; frame < 1200 && (first.enemyId == 70 || second.enemyId == 70); ++frame) {
                    if (first.enemyId == 70)
                        assert(!playGuardDialogue(&first));
                    if (second.enemyId == 70)
                        assert(!playGuardDialogue(&second));
                }
                assert(cueCount == 4 && first.lockTarget == &second && second.lockTarget == &first);
                for (int i = 0; i < 4; ++i) {
                    assert(cues[i] == line.sounds[i]);
                    assert(speakers[i] == (i & 1 ? &second : &first));
                }
                int a = line.frames[0] * hz / 60;
                int b = line.frames[1] * hz / 60;
                int c = line.frames[2] * hz / 60;
                assert(times[0] == 1 && times[1] == times[0] + a);
                assert(times[2] == times[0] + a + b + 1);
                assert(times[3] == times[1] + b + c + 1);
                assert(first.enemyId == line.resumeBehavior);
                assert(second.enemyId == (currentStage == 30 && !layout ? 32 : line.resumeBehavior));
                assert(!(first.lighting.motionFlags & 1) && !(second.lighting.motionFlags & 1));
            }
        }
    }

    reset();
    currentStage = 1;
    assert(guardDialogueIndex() == -1 && !playGuardDialogue(&first));
    assert(!clipsPlayed && !modelCalls && first.enemyId == 70);
    stageLayout = 1;
    currentStage = 2;
    assert(guardDialogueIndex() == -1);
}

static void interrupted()
{
    reset();
    first.combatFlags = InhibitPatrolAction;
    assert(!playGuardDialogue(&first) && first.behaviorPhase == 0);
    first.combatFlags = TargetVisible;
    for (int i = 0; i < 60; ++i)
        assert(!playGuardDialogue(&first));
    assert(first.enemyId == 70 && first.conversation.visibleFrames == 60);
    playGuardDialogue(&first);
    assert(first.enemyId == 23 && first.alertState == 4 && first.animation == 12);

    reset();
    first.targetDistance = 299;
    first.combatFlags = TargetVisible;
    playGuardDialogue(&first);
    assert(first.enemyId == 23 && (stageActors.hitFlags & 4));
    reset();
    playGuardDialogue(&first);
    second.alertState = 16;
    playGuardDialogue(&first);
    assert(first.enemyId == 23 && first.alertState == 2);
    reset();
    fallen = 1;
    renderFrame = 32;
    playGuardDialogue(&first);
    assert(first.enemyId == 70);
    renderFrame = 64;
    playGuardDialogue(&first);
    assert(first.enemyId == 23 && (first.combatFlags & FoundFallen));

    reset();
    EnemyCommand route = {};
    EnemyCommand *routes[] = {&route, 0};
    first.enemyScripts = routes;
    assert(!interruptGuardDialogue(&first) && first.enemyId == 23 && (first.combatFlags & HasPatrol));
    assert(!interruptSceneryDialogue(&second) && second.enemyId == 25);
    assert(!interruptIdleGuard(&second) && second.enemyId == 23 && second.group == 16);
}

static void sceneryTiming()
{
    for (int hz = 50; hz <= 60; hz += 10) {
        reset(60);
        if (hz == 50)
            gameFlags = Timing50Hz;
        for (frame = 0; frame < 900 && (first.enemyId == 60 || second.enemyId == 60); ++frame) {
            scenery = frame >= 5;
            // The responder must enter the wait phase before the first line starts.
            if (second.enemyId == 60)
                playSceneryDialogue(&second);
            if (first.enemyId == 60)
                playSceneryDialogue(&first);
        }
        assert(first.lockTarget == &second && second.lockTarget == &first);
        assert(first.enemyId == 23 && second.enemyId == 25);
        assert(cueCount == 3 && cues[0] == 3191 && cues[1] == 3192 && cues[2] == 3193);
        assert(times[0] == 5 && times[1] == 196 && times[2] == 406);
    }
}

static void guardActions()
{
    for (int variant = 0; variant < 4; ++variant) {
        reset(58);
        first.enemyVariant = variant;
        int idleClips[] = {191, 192, 194, 191};
        assert(!idleStageGuard(&first) && first.animation == idleClips[variant] && first.group == 128);
        if (variant == 0) {
            for (int i = 0; i < 6; ++i) {
                first.flags |= AnimationEnded;
                idleStageGuard(&first);
            }
            assert(first.animation == 193 && first.conversation.frame == 0);
        }
        first.combatFlags = TargetVisible;
        first.conversation.visibleFrames = 60;
        idleStageGuard(&first);
        assert(first.alertState == 4 && first.enemyId == 23 && (stageActors.hitFlags & 1));
    }

    int characters[] = {57, 58, 61};
    int resumes[] = {34, 35, 37};
    for (int i = 0; i < 3; ++i) {
        reset(62);
        firstType.character = characters[i];
        assert(jumpIntoCombat(&first) == ButtonA && first.buttons == ButtonA && first.behaviorPhase == 1);
        assert(cueCount == 1 && cues[0] == 3461);
        assert(!jumpIntoCombat(&first) && first.enemyId == resumes[i] && first.behaviorPhase == 0);
    }
    reset();
    switchEnemyBehavior(&first, 48, -1);
    assert(first.type == &secondType && first.enemyId == 70);
    first.phase = 1;
    first.behaviorPhase = first.clashAttempt = 7;
    chooseEnemyClashInput(&first);
    assert(!first.behaviorPhase && !first.clashAttempt);
    first.phase = 2;
    secondType.clashMinPresses = 4;
    secondType.clashPressRange = 6;
    randomValue = 5;
    chooseEnemyClashInput(&first);
    assert(first.clash.presses == 9);
    randomValue = 1;
    chooseEnemyClashInput(&first);
    assert(first.clash.presses == 9);
    first.phase = 3;
    secondType.clashFollowFrame = 5;
    first.lighting.frame = 7;
    chooseEnemyClashInput(&first);
    assert(!first.buttons && !first.clashAttempt);
    ++first.lighting.frame;
    chooseEnemyClashInput(&first);
    assert(first.buttons == ButtonX && first.clashAttempt == 1);
    holdEnemy(&first);
    chooseEnemyClashInput(&first);
    assert(!first.buttons);
    advanceEnemy(&first);
    assert(first.buttons == Up);
}

static void decisions()
{
    reset(23);
    enemyResponses[23] = {
        [](Actor *) { return 1u; }, [](Actor *) { return 2u; }, [](Actor *) { return 3u; },
        [](Actor *) { return 4u; }, [](Actor *) { return 5u; }, [](Actor *) { return 6u; }
    };
    unsigned priority[] = {ReturnToPoint, FoundFallen, FoundObject, 32, 16, 4, HasPatrol};
    for (unsigned flag : priority)
        first.combatFlags |= flag;
    for (int i = 0; i < 7; ++i) {
        updateEnemyInput(&first);
        assert(first.buttons == 10 + i);
        first.combatFlags &= ~priority[i];
    }
    assert(chooseEnemyInput(&first) == 1 && (first.enemyFlags & RestartAtNearest));
    first.combatFlags = HasPatrol | RecoverMovement;
    first.recoveryFrames = 0;
    first.scriptFlags = CommandStarted;
    assert(chooseEnemyInput(&first) == 1 && first.recoveryFrames == -1);
    assert(!chooseEnemyInput(&first) && first.combatFlags == HasPatrol && !first.scriptFlags);
    first.alertState = 2;
    assert(chooseEnemyInput(&first) == 2);
    first.alertState = 4;
    assert(chooseEnemyInput(&first) == 3);
    first.alertState = 8;
    player.phase = 2;
    assert(!chooseEnemyInput(&first));
    gameFlags = SplitScreen;
    playerActors[1] = &second;
    assert(chooseEnemyInput(&first) == LeftThumb);
    first.combatFlags = AlertStance;
    first.lighting.renderFlags = 0x100000;
    first.flags9c = 1;
    assert(chooseEnemyInput(&first) == 6 && changes == 1 && first.queuedInput == 0x80000000);
    first.lighting.modelId = 15;
    clips[224].offset = 25;
    first.queuedInput = 0;
    assert(chooseEnemyInput(&first) == 6 && changes == 1 && !first.queuedInput);
    first.alertState = 4;
    assert(chooseEnemyInput(&first) == 5);
    first.alertState = 2;
    assert(chooseEnemyInput(&first) == 4 && changes == 2);
    first.alertState = 0;
    assert(chooseEnemyInput(&first) == LeftThumb);
    missionFlags = 2;
    assert(chooseEnemyInput(&first) == 1 && changes == 3);
    first.alertState = 1;
    assert(chooseEnemyInput(&first) == 1 && first.alertHistory == 15);

    for (int trigger = 0; trigger < 8; ++trigger) {
        for (int history = 0; history < 16; ++history) {
            first.alertHistory = history;
            first.enemyFlags = trigger << 6;
            first.scriptIndex = 0;
            first.commandIndex = 7;
            bool change = ((trigger & 1) && (history & 4)) || ((trigger & 2) && (history & 2))
                || ((trigger & 4) && (history & 8));
            assert(!selectAlertScript(&first));
            assert(first.scriptIndex == change && first.commandIndex == (change ? 0 : 7));
            assert(first.alertHistory == (change ? 0 : history));
        }
    }
}

static void exits()
{
    reset();
    first.playerIndex = 1;
    KimTo kim = {};
    PoisonCloud poison = {};
    SikiTrail trail = {};
    ActorAttachment left = {}, right = {};
    int callbacks = 0;
    for (int i = 0; i < 114; ++i) {
        if (!enemyExitActions[i])
            continue;
        ++callbacks;
        removed = 0;
        controlLocks = 17;
        first.enemyEffects[3] = i == 29 ? (Task *)&kim : i == 43 ? (Task *)&poison : (Task *)&trail;
        first.attachment = &left;
        left.children[0] = &left;
        left.children[1] = &right;
        right.children[0] = &right;
        exitCode = 0;
        enemyExitActions[i](&first);
        switch (i) {
        case 25: case 26: case 27:
            assert(exitCode == 25);
            break;
        case 33: case 34:
            assert(exitCode == 33 && controlLocks == 1);
            break;
        case 61: case 72:
            assert(exitCode == 61);
            break;
        case 104: case 106:
            assert(!left.children[0] && !right.children[0]);
            break;
        case 105: case 107:
            assert(!left.children[0] && right.children[0]);
            break;
        default:
            assert(exitCode == i);
        }
        if (i == 36 || i == 63)
            assert(removed == &first.attackBody);
        if (i == 29 || i == 43 || i == 63) {
            assert(!first.enemyEffects[3]);
            removed = 0;
            exitCode = 0;
            enemyExitActions[i](&first);
            assert(!exitCode && !removed);
        }
    }
    assert(callbacks == 15);
}

int main()
{
    dialogueTiming();
    interrupted();
    sceneryTiming();
    guardActions();
    decisions();
    exits();
}
