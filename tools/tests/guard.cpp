#include "guard.h"
#include "item_use.h"

ApiMatrix *apiRotateX(ApiMatrix *out, float angle)
{
    assert(angle == 0);
    assignMatrix(out, &identity);
    return out;
}
ApiMatrix *apiRotateY(ApiMatrix *out, float angle) { return apiRotateX(out, angle); }

static int guardCalls, magicGuards;
static void enemyGuard(Actor *actor)
{
    assert(actor == &first);
    actor->buttons |= ButtonB;
    ++guardCalls;
}

Task *createMagicGuard(ModelLighting *model, Vec4 *point, float size)
{
    assert(model == &player.lighting && size == 80);
    assert(point->y == -120 && point->z == -45);
    ++magicGuards;
    return nullptr;
}

static void guardSelection()
{
    resetHit();
    inputCodes = 0;
    actions[29] = standByAction;
    player.buttons = ButtonB;
    player.type->impactDuration = 3;
    player.impactDuration = 24;
    first.impactTime = 5;
    assert(checkPlayerGuard(&player, &first) == NoGuard);
    actions[29] = guardHitAction;
    first.position.z = 40;
    assert(checkPlayerGuard(&player, &first) == NoGuard);
    first.position.z = -40;
    first.damageFlags = 0x80;
    assert(checkPlayerGuard(&player, &first) == NoGuard);
    first.damageFlags = 0;
    assert(checkPlayerGuard(&player, &first) == GuardHit && player.impactDuration == 19);
    activeSkills[0] = Block;
    assert(checkPlayerGuard(&player, &first) == GuardHit && player.impactDuration == 14);
    player.buttonBWindow = 1;
    assert(checkPlayerGuard(&player, &first) == AttackParried && player.impactDuration == 9);
    first.impactTime = 9;
    assert(checkPlayerGuard(&player, &first) == GuardBroken && player.impactDuration == 24);
    first.damageFlags = 64;
    assert(checkPlayerGuard(&player, &first) == GuardBroken);
    player.stateFlags = 0x1000000;
    assert(checkPlayerGuard(&player, &first) == AlreadyParrying);
    player.stateFlags = 0x4000;
    assert(checkPlayerGuard(&player, &first) == GuardHit);
    player.stateFlags = player.buttons = 0;
    player.statusFlags = 1;
    scriptDraws({{100, 19}, {100, 20}});
    assert(checkPlayerGuard(&player, &first) == GuardHit);
    assert(checkPlayerGuard(&player, &first) == NoGuard);

    ActorAttachment item = {};
    first.attachment = &item;
    first.impactDuration = 8;
    first.type->impactDuration = 1;
    behaviors[7] = enemyGuard;
    for (int id : {22, 24}) {
        item.id = id;
        assert(checkEnemyGuard(&first, &player) == NoGuard && !guardCalls);
    }
    item.id = 1;
    player.impactTime = 4;
    first.action = 18;
    assert(checkEnemyGuard(&first, &player) == NoGuard && !guardCalls);
    first.action = 19;
    assert(checkEnemyGuard(&first, &player) == GuardHit && guardCalls == 1 && first.impactDuration == 4);
    assert(checkEnemyGuard(&first, &player) == GuardBroken && guardCalls == 2 && first.impactDuration == 8);
    first.attachment = nullptr;
    behaviors[7] = active;
}

static void guardActions()
{
    guardSelection();
    actions[82] = guardBreakAction;
    actions[86] = parryAction;
    actions[87] = deflectedAction;
    for (int id : {41, 47, 48, 55, 56, 12, 21}) {
        resetHit();
        first.lighting.modelId = id;
        first.stateFlags = id == 21 ? 0x200 : 0;
        player.damage = 10;
        deflectAttack(&first, &player);
        assert(first.impact.source == &player && first.lastAttacker == &player);
        assert(first.shotSubject == &first && first.shotTarget == &player);
        if (id == 12) {
            channels = 1;
            assert(first.action == 87);
            first.updateAction(&first);
            assert(first.animation == 67 && (first.flags & AnchorsSet));
            assert(first.slideSpeed == -13 * 0.8f && first.movement.z == -13);
            first.flags |= AnimationEnded;
            first.updateAction(&first);
            assert(first.action == 3 && !(first.flags & AnchorsSet) && channels == 2);
        } else {
            assert(first.action == (id == 21 ? 75 : id == 47 || id == 48 ? 73 : 71));
            assert(player.damage == (id == 21 ? 10 : 0) && lastSound == 27);
        }
    }
    resetHit();
    setActorAction(&player, 86);
    channels = 1;
    player.updateAction(&player);
    assert(player.animation == 66 && checkPlayerGuard(&player, &first) == AlreadyParrying);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    assert(!player.stateFlags && channels == 2);
    for (int heavy : {0, 1}) {
        resetHit();
        gameFlags = heavy ? Timing50Hz : 0;
        player.impact.source = &first;
        first.damageFlags = heavy;
        setActorAction(&player, 82);
        player.updateAction(&player);
        assert(player.animation == 67 && player.impact.reactionDelay == (heavy ? 6 : 8));
        for (int i = 0; i < 11; ++i)
            player.updateAction(&player);
        assert(!player.speedDecay && player.movement.z == (heavy ? 90 : 56));
        player.flags |= AnimationEnded;
        player.updateAction(&player);
        assert(player.action == 3 && !(player.flags & AnchorsSet));
        resetHit();
        channels = 1;
        player.lighting.modelId = heavy ? 12 : 21;
        player.impact.source = &first;
        first.damageFlags = heavy;
        player.buttons = ButtonB;
        setActorAction(&player, 29);
        player.updateAction(&player);
        int distance = heavy ? 15 : 7;
        assert(player.animation == 64 && player.movement.z == distance && first.lighting.slowFrames == 4);
        player.flags |= AnimationEnded;
        player.updateAction(&player);
        assert(player.action == 1 && channels == 2);
        assert(std::fabs(player.movement.z - distance * 2.6f) < 0.001f);
    }
    assert(guardChannels == 4 && magicGuards == 2);
}
