#include "damage_contact.h"
#include "enemy.h"

Actor *pendingDefeatSource;
void idleActor(Actor *) {}
void startPairedEffect(JointScene *active, int option)
{
    assert(active == &scene && !option);
    ++effects;
}

static int sceneHits;
int damageActor(Actor *target, float damage, CollisionBody *source)
{
    assert(target == playerActors[0] && source == &copies[2]);
    assert(!target->impact.reaction && !source->damageFlags);
    target->health -= damage;
    ++sceneHits;
    return 0;
}

static void runPairedScene(int model, int stage, int capacity)
{
    allocated = freed = overlays = effects = sceneHits = shots = events = 0;
    actions[12] = pairedLeadAction;
    actions[13] = pairedHelperAction;
    actions[14] = pairedVictimAction;
    online = modelEnded = false;
    limit = capacity;
    currentStage = stage;
    for (int i = 0; i < 3; ++i) {
        cast[i] = {};
        cast[i].type = &type;
        cast[i].animations = motions;
        cast[i].attachment = &attachments[i];
        cast[i].playerIndex = i;
        cast[i].health = 100;
        attachments[i].id = i;
    }
    Actor *lead = cast + 2, *victim = cast;
    playerActors[0] = victim;
    pendingDefeatSource = cast + 1;
    lead->category = 1050;
    lead->lighting.modelId = model;
    lead->stagePosition = {10, 30, 50, 1};
    victim->impact.reaction = 1;
    victim->lighting.renderFlags = 0x1000;
    bindings[0].mode = bindings[1].mode = 49;
    assert(startPairedScene(lead, victim));
    assert(stageActors.jointSceneActive && timerFlags == 1 && controlLocks == 7 && eventBlockers == 1);
    assert(victim->updateAction == idleActor && scene.original[0] == lead && scene.original[2] == victim);
    assert(scene.original[1] == (model == 50 ? pendingDefeatSource : lead));
    assert(scene.firstShot == (model == 50 ? 41 : 43) && scene.action == 12);
    assert(scene.position.y == (stage == 0 ? 566 : stage == 4 ? -3549 : stage == 18 ? -9970 : 8000));
    for (int i = 0; i < 10 && scene.phase < 4; ++i)
        tick();
    if (capacity == 3) {
        assert(scene.phase == 4 && effects == 1 && overlays == 8);
        assert(!copies[0].playerIndex && copies[0].shotSubject == &copies[2]);
        assert(copies[0].partner == &copies[1] && copies[1].partner == &copies[0]);
        assert(copies[1].action == 13 && copies[2].action == 14 && copies[2].sharedAnimations == motions);
        assert(copies[2].events == scene.events && (copies[2].lighting.renderFlags & 0x1000));
        tick();
        assert(copies[0].action == 12 && scene.phase == 5 && shots == 1 && events == 1);
        for (int role = 0; role < 3; ++role) {
            assert(copies[role].animation == 164 + role);
            assert((copies[role].flags & AnchorsSet) && !copies[role].requests);
            assert(bool(copies[role].flags & SharedAnimation) == bool(role));
        }
        int count = 0;
        for (auto *event = scene.events; event->type != FrameEnd; ++event) {
            assert(++count <= 51);
            if (event->type == FrameParamCallback) {
                auto callback = (ActorParamAction)(unsigned long)event->value;
                assert(callback == damageScenePlayer);
                callback(&copies[2], &event->param);
            } else {
                assert(event->type == FrameSound);
            }
        }
        assert(count == (model == 50 ? 51 : 5));
        assert(sceneHits == (model == 50 ? 11 : 1) && victim->health == (model == 50 ? 40 : 80));
        copies[0].flags |= AnimationEnded;
        copies[1].flags |= AnimationEnded;
        tick();
        assert(copies[0].requests && copies[1].requests && !copies[2].requests);
        copies[2].flags |= AnimationEnded;
        tick();
        assert(scene.phase == 5 && copies[2].requests && events == 3);
        tick();
    }
    assert(scene.phase == 100);
    tick();
    assert(!suspended && !eventBlockers);
    tick();
    assert(victim->action == 85 && victim->damageSource == lead && victim->damageCategory == 1050);
    tick();
    assert(freed == capacity);
    allocated = 0;
    for (int i = 0; i < 3; ++i)
        tick();
    assert(!controlLocks && timerFlags == 1 && bindings[0].mode == -1 && bindings[1].mode == 49);
    tick();
    assert(!stageActors.jointSceneActive && !timerFlags && freed == capacity + 1);
}

static void checkPairedScenes()
{
    cast[0].lighting.modelId = 50;
    pendingDefeatSource = nullptr;
    assert(!startPairedScene(cast, cast + 1) && stageActors.jointSceneActive);
    pendingDefeatSource = cast + 2;
    pendingDefeatSource->health = 0;
    assert(!startPairedScene(cast, cast + 1));
    for (int i = 0; i < 4; ++i)
        runPairedScene(50, 0, i);
    runPairedScene(20, 4, 3);
    runPairedScene(20, 18, 3);
    runPairedScene(50, 30, 3);
}
