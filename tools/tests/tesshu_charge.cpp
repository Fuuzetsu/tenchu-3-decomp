#include "charge.h"
#include "character.h"

static bool charging;

Task *createCharge(int index)
{
    assert(!index && !charging);
    charging = true;
    return nullptr;
}

void releaseCharge(int index)
{
    assert(!index && charging);
    charging = false;
}

static void startStrike(int timing)
{
    reset();
    player.type->character = Tesshu;
    gameFlags = timing;
    player.action = 57;
    player.attack.target = &first;
    player.attack.turn = -0.5f;
    player.attack.blend = 6;
    player.buttons = ButtonX;
    tesshuChargeAction(&player);
    assert(charging && player.phase == 1 && player.animation == 118);
    assert(player.postAction == turnAttackNegative && (player.flags & AnchorsSet));
    tesshuChargeAction(&player);
    assert(player.phase == 1 && charging);
    player.flags |= AnimationEnded;
    tesshuChargeAction(&player);
    assert(player.phase == 2 && player.animation == 119 && player.damage == 10);
    assert(player.slideSpeed == 12 && player.attack.impactTime == 50);
}

static void tesshuCharge()
{
    startStrike(0);
    assert(player.chargeTime == 1 && !player.phaseFrame);
    player.buttons = 0;
    tesshuChargeAction(&player);
    assert(!charging && player.phase == 3 && player.animation == 120);
    assert(player.events == tesshuQuickStrike && player.impactTime == 50);
    assert(player.events[5].type == FrameBeginAttack && player.events[5].frame == 17);
    player.lighting.frame = 10;
    tesshuChargeAction(&player);
    assert(lastEvent == FrameSound && player.movement.z == -12);
    player.lighting.frame = 23;
    activeSkills[0] = 0;
    player.queuedInput = 1;
    tesshuChargeAction(&player);
    assert(player.action == 57);
    activeSkills[0] = UpperStraightCombo;
    auto saved = actions[58];
    actions[58] = active;
    tesshuChargeAction(&player);
    assert(player.action == 58 && player.updateAction == active);
    actions[58] = saved;
    activeSkills[0] = 0;

    startStrike(0);
    while (player.chargeTime < 15)
        tesshuChargeAction(&player);
    assert(player.phaseFrame == 0 && player.damage == 10);
    tesshuChargeAction(&player);
    assert(player.phaseFrame == 1 && player.slideSpeed == 15.5f);
    player.buttons = 0;
    tesshuChargeAction(&player);
    assert(!charging && player.events == tesshuChargedStrike && player.impactTime == 50);
    assert(player.events[0].type == FrameBeginAttack && player.events[0].frame == 11);
    player.flags |= AnimationEnded;
    tesshuChargeAction(&player);
    assert(player.action == 3 && player.animation == 12 && !(player.flags & AnchorsSet));

    for (int timing : {0, int(Timing50Hz)}) {
        startStrike(timing);
        int frames = 1;
        while (player.phaseFrame < 3 && frames < 200) {
            float before = player.chargeTime, damage = player.damage;
            tesshuChargeAction(&player);
            ++frames;
            if (before == 60 && !timing) {
                assert(player.phaseFrame == 2);
                assert(std::fabs(player.damage - damage - 5.0f / 6) < 0.00001f);
            }
            if (player.phaseFrame == 3)
                assert(player.chargeTime == before && player.damage >= damage + 20);
        }
        assert(charging && frames == (timing ? 152 : 181));
        tesshuChargeAction(&player);
        assert(!charging && player.phase == 3 && player.animation == 121);
        assert(player.events == tesshuFullStrike && player.impactTime == int(player.attack.impactTime));
        player.lighting.frame = 10;
        tesshuChargeAction(&player);
        assert(player.movement.z == (timing ? -35 : -45));
        player.stateFlags |= 0x200;
        player.flags |= AnimationEnded;
        tesshuChargeAction(&player);
        assert(player.action == 28);
    }
}
