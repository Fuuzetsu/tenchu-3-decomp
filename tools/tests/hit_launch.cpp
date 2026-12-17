#include "item_actions.h"
#include "stealth.h"

static WorldItem dropped[8];
static CaltropGroup scattered;
static int spawned;

float randomUnit() { return 0.75f; }
WorldItem *spawnItem(Actor *owner, int id, int mode)
{
    assert((owner == &player && mode == 7) || (owner == &first && mode == 5));
    assert(spawned < 8);
    dropped[spawned].category = ItemCodeBase + id;
    return &dropped[spawned++];
}
CaltropGroup *createCaltropGroup(Actor *owner, ModelLighting *model, int mode)
{
    assert((owner == &player || owner == &first) && model == &owner->lighting && mode == 7);
    return &scattered;
}

static void itemLoss()
{
    resetHit();
    stageSignals = 0;
    player.bag.selected = -1;
    for (int id : {3, 4, 7, 8, 9, 53, 59})
        player.bag.slots[player.bag.size++] = {(short)id, 1, 0};
    assert(!tryLoseItems(&first));
    player.type->character = 100;
    assert(!tryLoseItems(&player));
    player.type->character = 0;
    scriptDraws({{320, 11}});
    assert(!tryLoseItems(&player));
    scriptDraws({{320, 10}, {3, 2}, {100, 50}, {50, 20}, {50, 15}, {3, 1}, {100, 21}});
    assert(tryLoseItems(&player) && lost.count == 3 && lost.actor == &player && !lost.phase);
    assert(lost.codes[0] == 10003 && lost.codes[1] == 10009 && lost.codes[2] == 10008);
    assert(lost.scores[0] == 50 && lost.scores[1] == 21 && lost.scores[2] == 15);
    assert(lost.alternate == destroyOnStageEnd && lost.update == dropLostItems);
    spawned = destroyed = 0;
    scriptDraws({{5, 3}, {5, 1}, {5, 0}, {5, 0}});
    lost.update(&lost);
    lost.update(&lost);
    assert(!spawned && player.bag.size == 7 && lost.delay == 1);
    lost.update(&lost);
    assert(spawned == 1 && dropped[0].category == 10003 && !carriedCount(10003, &player.bag));
    assert(std::fabs(dropped[0].heading - pi * 0.5f) < 0.0001f);
    lost.update(&lost);
    assert(spawned == 2 && dropped[1].category == 10009);
    lost.update(&lost);
    assert(spawned == 2 && scattered.released == 1 && !carriedCount(10008, &player.bag));
    lost.update(&lost);
    assert(destroyed == 1 && player.bag.size == 4);
    scriptDraws({{320, 1}, {3, 0}, {50, 30}});
    assert(tryLoseItems(&player) && lost.count == 1 && lost.codes[0] == 10004);
    stageSignals = EndStage;
    lost.update(&lost);
    assert(destroyed == 2 && player.bag.size == 4);
    stageSignals = 0;
    rejectLoss = true;
    scriptDraws({{320, 0}, {3, 0}, {50, 0}});
    assert(tryLoseItems(&player) && player.bag.size == 4);
    rejectLoss = false;
    player.bag.slots[0].item = 3;
    player.bag.slots[1].item = 4;
    scriptDraws({{320, 0}, {3, 0}, {100, 40}, {1, 0}, {50, 40}, {5, 0}});
    assert(tryLoseItems(&player) && lost.codes[0] == 10003);
    assert(takeItem(10003, &player.bag));
    lost.update(&lost);
    assert(destroyed == 3 && spawned == 2 && drawIndex == drawCount);
}

static void hitLaunch()
{
    itemLoss();
    for (bool front : {false, true}) {
        for (int strong : {0, 1}) {
            for (bool airborne : {false, true}) {
                resetHit();
                actions[73] = launchHitAction;
                first.position.z = front ? -40 : 40;
                player.stateFlags = airborne ? 0x200 : 0;
                applyHitReaction(&player, &first, 2 | strong);
                player.updateAction(&player);
                int anim = (front ? 26 : 29) + 9 * strong;
                assert(player.animation == anim + airborne && hitVoice == 10 + strong);
                assert(player.phase == 1 + airborne && player.postAction == moveLaunchedActor);
                assert(player.impact.knockedDown == !front && player.impact.landing == landFromHit);
                bool fast = front != (strong != 0);
                assert(player.speedDecay == (front ? -1 : 1) * (fast ? 24 : 15));
                player.postAction(&player);
                assert(player.movement.y == (fast ? -13.5f : -13.0f));
                assert(player.dropSpeed == (fast ? 12.5f : 12.0f));
                if (!airborne) {
                    player.flags |= AnimationEnded;
                    player.updateAction(&player);
                    assert(player.phase == 2 && player.animation == anim + 1);
                }
                player.lighting.frame = 13;
                player.updateAction(&player);
                assert(player.impact.landingPhase == 1 && !(player.flags & ActorInEvent));
                player.landingPosition.y = 30;
                player.flags |= ActorLanded;
                scriptDraws({{320, 11}});
                player.updateAction(&player);
                assert(player.lighting.position.y == 30 && player.animation == anim + 2);
                assert(player.impact.landingPhase == 3 && player.postAction == idleActor);
                player.flags |= AnimationEnded;
                player.updateAction(&player);
                assert(player.animation == (front ? 41 : 43) && player.enemyDelay == 59);
                assert(player.impact.landingPhase == 5 && player.phaseFrame == 1);
            }
        }
    }

    resetHit();
    actions[85] = spinningHitAction;
    animations[161].offset = 7;
    animations[161].bank = 3;
    applyHitReaction(&player, &first, 0x1000);
    player.updateAction(&player);
    assert(player.animation == 159 && player.impact.landing == landFromSpin);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    assert(player.animation == 160 && player.phase == 2);
    player.landingPosition = {12, 30, 50, 1};
    player.flags |= ActorLanded;
    player.updateAction(&player);
    assert(player.animation == 160);
    player.flags |= AnimationEnded;
    scriptDraws({{320, 11}});
    player.updateAction(&player);
    assert(player.animation == 161 && player.impact.landingPhase == 3);
    float x = player.lighting.position.x - 12;
    float z = player.lighting.position.z - 50;
    assert(std::fabs(std::sqrt(x * x + z * z) - (4 - std::sqrt(5.0f))) < 0.0001f);
    player.lighting.frame = 30;
    player.updateAction(&player);
    assert(player.impact.landingPhase == 4 && player.stateFlags == 0x1400);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    assert(player.impact.landingPhase == 6 && player.enemyDelay == 59 && player.animation == 43);

    resetHit();
    player.impact.source = &first;
    droppedHitAction(&player);
    assert(player.cameraMode == 17 && player.animation == 170 && player.lighting.position.y == 40);
    gameFlags = Timing50Hz;
    player.dropSpeed = -46;
    player.postAction(&player);
    assert(player.movement.y == 46 && player.dropSpeed == -36.2f && (player.flags & 0x40000));
    activeSkills[0] = Ukemi;
    player.buttons = LeftTrigger;
    player.flags |= ActorLanded;
    droppedHitAction(&player);
    assert(player.action == 104 && player.updateAction == ukemiRollAction && drawIndex == drawCount);
}
