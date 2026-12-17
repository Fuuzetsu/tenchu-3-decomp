#include "attack_selection.h"
#include "replay_effects.h"

static int flashMode;
static int prayers, dashes, charges, flashes, refreshes;
Task *createRfsPrayer(ModelLighting *model, int *action)
{
    assert(model == &player.lighting && action == &player.action);
    ++prayers;
    return nullptr;
}

Task *createRfsDash(ModelLighting *model)
{
    assert(model == &player.lighting);
    ++dashes;
    return nullptr;
}

Task *createRfsCharge(ModelLighting *model)
{
    assert(model == &player.lighting);
    ++charges;
    return nullptr;
}

Task *createWrathOfHeaven(ModelLighting *model, short mode, int option)
{
    assert(model == &first.lighting && mode == flashMode && !option);
    ++flashes;
    return nullptr;
}

void refreshPlayerCamera(short slot) { assert(!slot); ++refreshes; }

static void wrathActions()
{
    for (int rate : {50, 60}) {
        reset();
        gameFlags = rate == 50 ? Timing50Hz : 0;
        prayers = dashes = charges = flashes = refreshes = sounds = 0;
        player.action = 57;
        player.health = 71;
        wrathPrayer(&player);
        assert(player.phase == 1 && player.animation == 130 && prayers == 1);
        player.flags |= AnimationEnded;
        wrathPrayer(&player);
        assert(player.phase == 2 && player.animation == 131 && player.health == 1);
        assert(healthBeforeChange[0] == 71 && healthAfterChange[0] == 1);
        player.lighting.frame = 9;
        wrathPrayer(&player);
        assert(!dashes && player.movement.z == 0);
        player.lighting.frame = 10;
        wrathPrayer(&player);
        assert(dashes == 1 && player.movement.z == -33 && player.phase == 3);
        player.speedDecay = 50;
        player.lighting.frame = 20;
        wrathPrayer(&player);
        assert(player.movement.z == (rate == 50 ? -68 : -78));
        player.lighting.frame = 21;
        player.flags |= AnimationEnded;
        wrathPrayer(&player);
        assert(player.action == 3 && dashes == 1);

        player.shotSubject = &first;
        first.lastAttacker = &player;
        first.sharedAnimations = animations;
        first.health = rate == 50 ? 2001 : 100;
        setActorAction(&player, 52);
        setActorAction(&first, 53);
        wrathCharge(&player);
        wrathVictim(&first);
        assert(player.partner == &first && first.partner == &player);
        assert(player.shotId == 11 && first.shotTarget == &player);
        player.flags |= AnimationEnded;
        first.flags |= AnimationEnded;
        wrathCharge(&player);
        wrathVictim(&first);
        assert(charges == 1 && lastSound == 51 && sounds == 1);
        for (int i = rate * 2; i >= 0; --i) {
            assert(player.wrathTimer == i && first.wrathTimer == i);
            assert(player.phase == 2 && first.phase == 2);
            wrathCharge(&player);
            wrathVictim(&first);
            assert(sounds == (i > rate ? 1 : 2));
        }
        assert(player.phase == 3 && !player.partner && player.shotId == 12 && refreshes == 1);
        assert(first.phase == 3 && !first.partner && first.animation == 101);
        first.lighting.frame = 164;
        wrathVictim(&first);
        assert(!flashes);
        first.lighting.frame = 165;
        wrathVictim(&first);
        assert(flashes == 1 && first.phase == 4);
        first.flags |= AnimationEnded;
        wrathVictim(&first);
        assert(flashes == 1 && first.lighting.viewDetail[0] && first.lighting.viewDetail[1]);
        if (rate == 50) {
            assert(first.health == 1 && first.phase == 6 && first.animation == 43);
            assert(first.wrathTimer == rate && first.impact.getUpAnimation == 44);
        } else {
            assert(first.action == 24 && first.stateFlags == 0x80);
        }
        player.flags |= AnimationEnded;
        wrathCharge(&player);
        for (int i = rate; i >= 0; --i) {
            assert(player.phase == 4 && player.wrathTimer == i);
            wrathCharge(&player);
        }
        assert(player.action == 3 && !(player.combatFlags & 64));
    }
}

Task *createAfsPrayer(ModelLighting *model, int *action)
{
    assert(model == &player.lighting && action == &player.action);
    ++prayers;
    return nullptr;
}

static void ayameDashes()
{
    reset();
    first.position.z = -540;
    first.position.y = 200;
    assert(findAyameDashTarget(&player) == &first);
    first.position.z = -541;
    assert(findAyameDashTarget(&player) == &second);
    first.position.z = 0;
    first.position.y = 201;
    second.flags = ActorInEvent;
    assert(findAyameDashTarget(&player) == &third);
    third.stateFlags = 0x80000;
    assert(!findAyameDashTarget(&player));
    list[0] = nullptr;
    list[1] = &peer;
    assert(findAyameDashTarget(&player) == &peer);

    for (bool hits : {false, true}) {
        reset();
        prayers = dashes = flashes = 0;
        flashMode = 1;
        player.action = 57;
        ayameWrath(&player);
        assert(player.phase == 1 && prayers == 1 && !player.dashCount);
        player.flags |= AnimationEnded;
        ayameWrath(&player);
        assert(player.phase == 3 && dashes == 1 && player.health == 1);
        if (hits) {
            player.shotSubject = &first;
            player.contact = &second;
            first.action = 53;
            first.shotTarget = first.lastAttacker = &player;
            first.sharedAnimations = animations;
            ayameWrathVictim(&first);
            assert(first.phase == 1 && first.animation == 99);
            ayameWrathVictim(&first);
            assert(first.phase == 1 && first.health == 100);
        }
        int attempts = hits ? 5 : 1;
        for (int i = 1; i <= attempts; ++i) {
            if (i > 1) {
                assert(player.phase == 2 && player.enemyTarget == &second);
                player.flags |= AnimationEnded;
                ayameWrath(&player);
            }
            assert(player.phase == 3 && player.animation == 131 && dashes == i);
            player.lighting.frame = 10;
            player.flags |= AnimationEnded;
            ayameWrath(&player);
            assert(player.dashCount == i);
        }
        assert(player.phase == (hits ? 5 : 4) && !player.enemyTarget);
        player.flags |= AnimationEnded;
        ayameWrath(&player);
        if (hits) {
            assert(player.phase == 6 && player.animation == 98);
            ayameWrathVictim(&first);
            assert(first.phase == 2 && flashes == 1 && first.health == -1900);
            assert(cutType == 1 && cutJoint == 10);
            first.flags |= AnimationEnded;
            ayameWrathVictim(&first);
            assert(first.action == 24 && first.stateFlags == 0x80);
            for (int i = 60; i >= 0; --i) {
                assert(player.chargeTime == i && player.phase == 6);
                ayameWrath(&player);
            }
        }
        assert(player.phase == 7 && player.animation == 172);
        player.flags |= AnimationEnded;
        ayameWrath(&player);
        assert(player.action == 3);
    }
}
