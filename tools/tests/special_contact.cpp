#include "damage_contact.h"
#include "fire_breath.h"
#include "gero.h"
#include "item_hook.h"

void returnHook(void *) { assert(false); }
int applyActorDamage(Actor *target, float amount, CollisionBody *source, unsigned flags)
{
    if (flags == 16)
        assert(amount == 2000 && source == &player && target->action == 53);
    else
        assert(!flags && source);
    target->previousHealth = target->health;
    target->health -= amount;
    return target->health < 1;
}

static WorldItem projectile;
static void itemHit(int category)
{
    resetHit();
    projectile = {};
    projectile.category = category;
    projectile.owner = &player;
    projectile.damage = 10;
    projectile.serial = 123;
    projectile.shape = 2;
    projectile.position = first.stagePosition;
    assert(checkSpecialContact(&first, &player) == ActorAttack);
}

static void specialContacts()
{
    itemHit(10001);
    player.type->animations = animations;
    actions[34] = active;
    assert(checkSpecialContact(&first, &projectile) == SpecialReaction);
    assert(first.sharedAnimations == animations && player.action == 33 && first.action == 34);
    assert(first.updateAction == active && stoppedChannels == 2 && (projectile.flags & RetireItem));
    for (int appearance : {0, 58}) {
        itemHit(10002);
        player.appearanceTimer = 10;
        first.type->appearance = appearance;
        assert(checkSpecialContact(&first, &projectile) == (appearance ? NormalDamage : SpecialReaction));
        assert(first.action == 79 && !player.appearanceTimer && !projectile.shape);
        assert((projectile.flags & ItemTriggered) && projectile.action == (appearance ? nullptr : returnHook));
        assert(checkSpecialContact(&first, &projectile) == IgnoreContact);
    }
    for (int id : {10005, 10006, 10023, 10027, 10055}) {
        itemHit(id);
        projectile.flags = IgnoreItemOwner;
        assert(checkSpecialContact(&player, &projectile) == IgnoreContact);
        assert(!(projectile.flags & RetireItem));
        assert(checkSpecialContact(&first, &projectile) == NormalDamage);
        assert(first.actorSerial == 123 && (projectile.flags & RetireItem));
        assert(first.effectSource == (id == 10055 ? &player : nullptr));
    }
    for (int id : {10009, 10010, 10018, 10030, 10042, 10050}) {
        for (int range : {0, 70, 120}) {
            itemHit(id);
            projectile.position.x += range;
            assert(checkSpecialContact(&first, &projectile) == SpecialReaction);
            assert(first.health == (range == 0 ? 50 : range == 70 ? 70 : 80));
            assert(first.action == (range == 120 ? 83 : id == 10018 || id == 10042 ? 81 : 73));
            assert(first.impact.reaction == (id != 10018 && id != 10042));
        }
    }
    itemHit(10054);
    first.category = 9200;
    assert(checkSpecialContact(&first, &projectile) == NormalDamage && projectile.damage == 5);
    for (int group : {1000, 3400, 9200}) {
        itemHit(10041);
        first.category = group;
        first.type->character = 37;
        first.stateFlags = 0x200;
        assert(checkSpecialContact(&first, &projectile) == IgnoreContact && !projectile.trappedActor);
        first.stateFlags = 0;
        assert(checkSpecialContact(&first, &projectile) == (group == 9200 ? IgnoreContact : SpecialReaction));
        assert(projectile.trappedActor == &first && (projectile.flags & ItemTriggered));
        assert(first.action == (group == 9200 ? 0 : 89) && first.health == (group == 1000 ? 90 : 100));
        assert(checkSpecialContact(&second, &projectile) == IgnoreContact);
    }
    itemHit(10041);
    player.bodyType = 2;
    player.health = 5;
    assert(checkSpecialContact(&player, &projectile) == SpecialReaction && !player.bodyType && player.action == 23);
    for (int id : {10008, 10011, 10022, 10059}) {
        itemHit(id);
        for (int character : {62, 73, 74, 75, 100}) {
            first.type->character = character;
            assert(checkSpecialContact(&first, &projectile) == IgnoreContact);
        }
        first.type->character = 0;
        assert(checkSpecialContact(&first, &projectile) == (id == 10008 ? NormalDamage : SpecialReaction));
        if (id != 10008)
            assert(first.action == 68);
    }
    itemHit(10043);
    assert(checkSpecialContact(&player, &projectile) == IgnoreContact);
    assert(checkSpecialContact(&first, &projectile) == SpecialReaction && first.action == 68);

    resetHit();
    FirePulse pulse = {};
    pulse.category = 13000;
    pulse.owner = &first;
    assert(checkSpecialContact(&first, &pulse) == IgnoreContact && !pulse.hit);
    assert(checkSpecialContact(&second, &pulse) == NormalDamage && pulse.hit);
    GeroContact mist = {};
    mist.category = 13001;
    mist.owner = &first;
    assert(checkSpecialContact(&first, &mist) == IgnoreContact && !mist.stop);
    assert(checkSpecialContact(&second, &mist) == NormalDamage && mist.stop);
    TrapContact trap = {};
    trap.category = 13004;
    assert(checkSpecialContact(&second, &trap) == SpecialReaction && trap.flags == 1 && second.action == 89);
    BlastContact blast = {};
    blast.category = 13002;
    first.stateFlags = 0x400;
    assert(checkSpecialContact(&first, &blast) == IgnoreContact && blast.flags == 16);
    first.stateFlags = 0;
    assert(checkSpecialContact(&first, &blast) == SpecialReaction && first.action == 73);
    ActorAttachment shot = {};
    shot.category = 10031;
    shot.owner = &player;
    assert(checkSpecialContact(&player, &shot) == IgnoreContact);
    assert(checkSpecialContact(&first, &shot) == NormalDamage);
    for (int id : {10015, 10032, 13003, 13006, 13007}) {
        itemHit(id);
        assert(checkSpecialContact(&first, &projectile) == NormalDamage);
        if (id == 13006) {
            first.stateFlags = 0x200;
            assert(checkSpecialContact(&first, &projectile) == IgnoreContact);
        }
    }
    itemHit(13005);
    assert(checkSpecialContact(&first, &projectile) == SpecialReaction && first.action == 68);
    itemHit(13010);
    assert(checkSpecialContact(&first, &projectile) == SpecialReaction && first.action == 73);
    first.category = 11000;
    first.impact.source = &player;
    assert(checkSpecialContact(&player, &first) == IgnoreContact);
    assert(checkSpecialContact(&second, &first) == NormalDamage);
    itemHit(12000);
    first.flameHits = 3;
    assert(checkSpecialContact(&first, &projectile) == IgnoreContact && first.health == 100);
    first.flameHits = 2;
    assert(checkSpecialContact(&first, &projectile) == SpecialReaction && first.health == 90);
}
