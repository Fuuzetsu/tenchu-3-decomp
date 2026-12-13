#include "damage_contact.h"
#include "replay_effects.h"

short pairedAttackDelay, puppetActive;
static int clothOff, cancels, puppets, handles, breathHits, scenes;

void Model::setCloth(int enabled)
{
    assert(!enabled);
    ++clothOff;
}

Task *createGuardCancel(ActorAttachment *, ModelLighting *, short joint, int option)
{
    assert(joint == 6 && !option);
    ++cancels;
    return nullptr;
}
Task *createPuppet(ModelLighting *model, float *health, short mode)
{
    assert(model == &player.lighting && health == &player.health && mode == 480);
    ++puppets;
    return nullptr;
}
Task *createHandle(Vec4 *point)
{
    assert(point->x == 3 && point->y == 7);
    ++handles;
    return nullptr;
}
Task *startBreathHitEffect(ModelLighting *model, short duration)
{
    assert(model == &player.lighting && duration == 120);
    ++breathHits;
    return nullptr;
}
int startPairedScene(Actor *attacker, Actor *target)
{
    assert(attacker == &first && target == &player);
    ++scenes;
    return 1;
}

static ActorAttachment offense, defense;
static void resetDispatch()
{
    static Model model;
    resetHit();
    stoppedChannels = 0;
    missionFlags = puppetActive = pairedAttackDelay = 0;
    offense = defense = {};
    player.lighting.instance = &model;
    player.attachment = &defense;
    first.attachment = &offense;
    player.contactType = 1;
    player.source = &first;
    player.impactDuration = 15;
    player.type->impactDuration = 3;
    first.serial = 50;
    first.impactTime = 5;
    first.damage = 10;
    first.type->animations = animations;
    actions[29] = guardHitAction;
    actions[38] = actions[39] = actions[52] = actions[53] = active;
}

static void damageDispatch()
{
    resetDispatch();
    player.flags = ActorInEvent;
    assert(!checkActorDamage(&player));
    player.flags = 0;
    player.damageGrace = 1;
    assert(!checkActorDamage(&player));
    player.damageGrace = 0;
    player.contactType = 0;
    assert(!checkActorDamage(&player) && player.health == 100);
    player.contactType = 1;
    for (int hit = 0; hit <= 4; ++hit) {
        first.serial = 50 + hit;
        assert(checkActorDamage(&player) == 2 && player.actorSerial == 50 + hit);
        assert(player.action == (hit == 4 ? 73 : 71) && player.impact.impactFrame == hit);
        assert(!checkActorDamage(&player) && player.health == 90 - hit * 10);
    }
    for (int id : {4, 6, 7}) {
        resetDispatch();
        offense.id = id;
        assert(checkActorDamage(&player) == 2 && player.action == 71);
        assert(first.damage == (id == 7 ? 6 : 17.5f));
        assert(first.damageFlags == (id == 7 ? 0x100 : 0x800));
    }
    resetDispatch();
    first.damageFlags = 0x100;
    player.impact.reaction = 1;
    player.bodyType = 2;
    player.health = 5;
    assert(checkActorDamage(&player) == 2 && player.action == 23);
    assert(!player.bodyType && !player.impact.reaction);

    for (int action : {29, 82, 86}) {
        resetDispatch();
        player.buttons = ButtonB;
        if (action == 82)
            first.impactTime = 15;
        if (action == 86) {
            activeSkills[0] = Block;
            player.buttonBWindow = 1;
            defense.id = 3;
        }
        assert(checkActorDamage(&player) == 2 && player.action == action && player.health == 100);
        assert(player.impact.source == &first && first.action == (action == 86 ? 87 : 0));
    }
    assert(cancels == 1);
    resetDispatch();
    currentStage = 9;
    stageEventIndex = 4;
    missionStats[0].character = Rikimaru;
    assert(!checkActorDamage(&player) && first.action == 87 && cancels == 2);
    resetDispatch();
    first.damageFlags = 0x4000;
    assert(checkActorDamage(&player) == 2 && puppetActive && player.flags9c);
    ++first.serial;
    assert(checkActorDamage(&player) == 2 && puppets == 1 && handles == 1);

    for (int flags : {0x200, 0x201, 0x202, 0x2000, 0x10200}) {
        resetDispatch();
        first.damageFlags = flags;
        flashCount = 0;
        assert(checkActorDamage(&player) == 2);
        if (flags == 0x10200) {
            assert(scenes == 1);
        } else if (flags == 0x2000) {
            assert(player.action == 39 && first.action == 0);
        } else if (flags == 0x202) {
            assert(player.action == 53 && first.phaseFrame == 1 && flashCount == 1);
        } else {
            assert(player.action == (flags & 1 ? 53 : 39) && first.action == player.action - 1);
            assert(player.sharedAnimations == animations && stoppedChannels == 2);
        }
    }

    resetDispatch();
    FirePulse pulse = {};
    pulse.owner = &first;
    pulse.category = 13000;
    pulse.damageFlags = 0x20;
    pulse.serial = 29;
    first.type->character = 31;
    player.source = &pulse;
    assert(checkActorDamage(&player) == 2 && player.action == 68 && pulse.hit && breathHits == 1);
    resetDispatch();
    WorldItem trap = {};
    trap.category = 10041;
    trap.owner = &first;
    trap.serial = 71;
    player.source = &trap;
    player.lighting.renderFlags = 0x80000000;
    assert(checkActorDamage(&player) == 2 && player.action == 89 && trap.trappedActor == &player);
    assert(clothOff == 1 && !player.lighting.renderFlags && player.lastAttacker == &first);
}
