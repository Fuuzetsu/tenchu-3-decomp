#include "damage_contact.h"

static void checkGuardDamage()
{
    for (int model : {0, 18}) {
        for (int damage : {10, 40}) {
            resetHit();
            first.lighting.modelId = model;
            first.preAction = idleActor;
            first.flags = GuardActive;
            first.guardTime = 50;
            first.type->guardDuration = 12;
            player.damage = damage;
            player.impactTime = 10;
            player.serial = 7;
            int hit = selectDamageReaction(&first, &player);
            if (damage == 40) {
                assert(hit == Flinch && first.health == 60);
                assert(first.preAction == idleActor && first.guardTime == (model ? 96 : 40));
            } else {
                assert(hit == EffectsOnly && first.actorSerial == 7 && first.guardTime == 40);
                assert(first.health == (model ? 80 : 90) && first.preAction == stepHitRecoil);
                for (int tick = 0; tick < 8; ++tick) {
                    first.preAction(&first);
                    if (tick == 1)
                        assert(std::fabs(first.movement.z - 6) < 0.001f);
                }
                if (first.preAction == stepHitRecoil)
                    first.preAction(&first);
                assert(first.preAction == idleActor && std::fabs(first.movement.z) < 0.001f);
            }
        }
    }
    for (int model : {27, 50}) {
        resetHit();
        first.lighting.modelId = model;
        first.type->guardDuration = 5;
        first.guardTime = 10;
        player.damage = 5;
        player.impactTime = 10;
        player.damageFlags = 0x802;
        assert(selectDamageReaction(&first, &player) == (model == 27 ? NoReaction : EffectsOnly));
        assert(first.health == 95 && !first.guardTime);
        assert(selectDamageReaction(&first, &player) == Flinch);
        assert(first.health == 90 && first.guardTime == 40 && (player.damageFlags & 1));
        assert(first.damageGrace == (model == 27 ? 0 : 12));
        first.stateFlags = 0x1000;
        first.guardFrame = 3;
        assert(selectDamageReaction(&first, &player) == Flinch && first.guardFrame == 4);
    }
}

static void playerDamageCases()
{
    resetHit();
    first.damage = 10;
    player.statusFlags = 1;
    assert(protectedDamage(&player, &first) == 7);
    first.damageFlags = 0x440000;
    assert(protectedDamage(&player, &first) == 5);
    first.damageFlags = 0x30000;
    assert(protectedDamage(&player, &first) == 3);
    player.action = 71;
    assert(selectDamageReaction(&player, &first) == RepeatedHit && player.health == 97);
    player.statusFlags = 0;
    player.action = 0;
    first.damageFlags = 0x60000;
    first.shotTarget = &player;
    assert(selectDamageReaction(&player, &first) == NoReaction && player.health == 97);
    first.damageFlags = 0x200;
    first.type->appearance = 27;
    currentStage = 5;
    for (int x : {4930, 4931, 6349, 6350}) {
        for (int z : {-4850, -4849, -3651, -3650}) {
            player.stagePosition.x = x;
            player.stagePosition.z = z;
            player.health = 100;
            bool inside = x > 4930 && x < 6350 && z > -4850 && z < -3650;
            assert(selectDamageReaction(&player, &first) == (inside ? PairedAttack : WallImpact));
            assert(player.health == (inside ? 100 : 90));
        }
    }
    currentStage = 0;
    first.damageFlags = 0x202;
    first.category = 3;
    player.health = 20;
    assert(selectDamageReaction(&player, &first) == SpinHit && player.health == 10);
    assert(selectDamageReaction(&player, &first) == PairedFinish && player.health == 10);
    blocked = 1;
    assert(selectDamageReaction(&player, &first) == NoReaction && sight == 1);
}

static void damageReactions()
{
    checkGuardDamage();
    playerDamageCases();
    for (int model : {40, 41, 42, 53, 55, 56, 57, 71}) {
        resetHit();
        first.lighting.modelId = model;
        player.damage = 12;
        assert(selectDamageReaction(&first, &player) == Flinch && first.health == 100);
        player.damageFlags = 0x802;
        int expected = model == 40 || model == 42 || model == 53 ? Launch : Flinch;
        assert(selectDamageReaction(&first, &player) == expected && first.health == (model == 71 ? 100 : 88));
    }
    for (int model : {0, 47, 48, 49, 58}) {
        resetHit();
        first.lighting.modelId = model;
        player.damage = 5;
        player.damageFlags = 4;
        assert(selectDamageReaction(&first, &player) == (model == 58 ? Flinch : KnockBack));
        assert(first.health == 95);
        first.stateFlags = 0x400;
        assert(selectDamageReaction(&first, &player) == NoReaction && first.health == 95);
        player.damageFlags = 8;
        assert(selectDamageReaction(&first, &player) == ProneHit && first.health == 90);
        first.stateFlags = 0;
        player.damageFlags = 32;
        assert(selectDamageReaction(&first, &player) == BarrierHit);
    }
}
