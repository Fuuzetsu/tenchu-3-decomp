#include "block_pool.h"
#include "terrain.h"

BlockPool resourcePool;
void BlockPool::resize(PoolAddress *, unsigned) { assert(false); }

static int handsVisible, handLoads, handDraws, handReleases, handReady;
static int clips[3];

signed char areaIsActive(const Vec4 *site, int *layer)
{
    assert(site == handZones && !layer);
    return handsVisible;
}

void prepareHandTrap() {}
float terrainHeight(const Vec4 *) { return -420; }

int loadActorModel(ModelLighting *, int id, int option)
{
    assert(id == 63 && !option);
    ++handLoads;
    return handReady;
}

void releaseActorModel(ModelLighting *model)
{
    assert(model == &hands.hands[handReleases].lighting);
    ++handReleases;
}

void initModelAnimation(ModelLighting *model, int bank, int offset)
{
    assert(bank == 63 && offset >= 2 && offset <= 6);
    for (int i = 0; i < 3; ++i) {
        if (model == &hands.hands[i].lighting) {
            clips[i] = offset;
            return;
        }
    }
    assert(false);
}

int drawActorModel(ModelLighting *model, int mode)
{
    assert(mode == (model->flags & 0x20000 ? 0x3002 : 2));
    return ++handDraws;
}

static void handTrap()
{
    resetHit();
    stageSignals = destroyed = 0;
    for (int i = 3; i < 8; ++i)
        list[i] = nullptr;
    assert(startHandTrap() == &hands);
    hands.update(&hands);
    assert(handLoads == 3 && !hands.hands[0].phase);
    handReady = 1;
    for (int i = 0; i < 3; ++i)
        hands.update(&hands);
    assert(handLoads == 6 && hands.phase == 10 && hands.alternate == redrawHandTrap);
    for (TrapHand &hand : hands.hands) {
        assert(hand.category == 13004 && hand.shape == 2 && hand.height == -200);
        assert(hand.flags == HandLoaded && hand.trap == &hands);
    }
    TrapHand &grip = hands.hands[0];
    grip.lighting.flags = 0x20000;
    hands.alternate(&hands);
    assert(handDraws == 3 && !handFrames);
    hands.update(&hands);
    assert(hands.update == waitForHandTrap);
    player.stagePosition = handZones[1];
    player.stagePosition.y = -2000;
    assert(triggerHandTrap(&hands));
    player.stagePosition.x += 150;
    assert(!triggerHandTrap(&hands));
    player.stagePosition = handZones[0];
    player.stateFlags = 0x80;
    assert(!triggerHandTrap(&hands));
    player.stateFlags = 0;
    handsVisible = 1;
    hands.update(&hands);
    assert(hands.update == updateHandTrap);
    hands.update(&hands);
    assert(grip.phase == 1 && hands.delay == 31.5f && clips[0] == 2);
    assert(grip.position.y == -260 && grip.position.x == player.stagePosition.x + 60);
    assert(lastSound == 0xd85);
    hands.update(&hands);
    assert(grip.phase == 2 && clips[0] == 5 && list[3] == &grip && actorBodyCount == 4);
    actions[89] = trappedAction;
    assert(checkSpecialContact(&player, &grip) == SpecialReaction && (grip.flags & HandCaught));
    player.impact.source = &grip;
    player.pressedButtons = ButtonX;
    player.updateAction(&player);
    channels = 1;
    assert(player.action == 89 && player.trapTime == 360);
    hands.update(&hands);
    assert(hands.grip == &grip && hands.flags == TrapHolding && actorBodyCount == 3);
    assert(clips[0] == 3 && lastSound == 67);
    for (int i = 0; i < 71; ++i) {
        player.updateAction(&player);
        hands.update(&hands);
    }
    assert(player.trapTime == 5 && player.action == 89 && hands.nextAngle == 2);
    assert(clips[1] == 3 && clips[2] == 3);
    assert(hands.hands[1].position.z > player.stagePosition.z + 51);
    assert(hands.hands[2].position.z < player.stagePosition.z - 51);
    player.updateAction(&player);
    hands.update(&hands);
    assert(player.action == 3 && hands.flags == TrapCooling && hands.cooldown == 120);
    hands.update(&hands);
    hands.update(&hands);
    for (TrapHand &hand : hands.hands)
        assert(hand.update == emptyTask && !(hand.flags & HandActive) && clips[hand.index] == 6);

    hands.cooldown = 0;
    hands.update(&hands);
    assert(hands.cooldown == -1 && hands.flags == TrapCooling);
    hands.update(&hands);
    assert(!hands.flags);
    gameFlags = Timing50Hz;
    hands.delay = 0;
    hands.update(&hands);
    hands.update(&hands);
    assert(grip.phase == 2 && grip.reachTime == 30 && actorBodyCount == 4);
    grip.reachTime = 0;
    hands.update(&hands);
    assert(grip.update == withdrawHand && actorBodyCount == 3 && grip.reachTime == -1.2f);
    handsVisible = 0;
    hands.update(&hands);
    assert(clips[0] == 4 && hands.update == updateHandTrap);
    hands.update(&hands);
    hands.update(&hands);
    assert(hands.update == waitForHandTrap);
    playerActors[0] = nullptr;
    hands.update(&hands);
    assert(hands.update == releaseHandTrap && !hands.alternate && !handReleases);
    hands.update(&hands);
    assert(handReleases == 3 && destroyed == 1);
}
