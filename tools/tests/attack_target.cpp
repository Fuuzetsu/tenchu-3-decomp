#include "attack_target.h"

static void attackTargets()
{
    reset();
    first.position = {0, 199, -280, 1};
    second.position = {0, 200, -30, 1};
    third.position = {50, 0, -20, 1};
    assert(findAttackTarget(&player) == &first);
    first.position.z -= 1;
    assert(!findAttackTarget(&player));
    second.position.y = 0;
    assert(findAttackTarget(&player) == &second);
    second.stateFlags = 0x80;
    assert(!findAttackTarget(&player));
    second.stateFlags = 0;
    first.position = second.position;
    assert(findAttackTarget(&player) == &first);
    // Character 10 aborts the scan without clearing the candidate already selected.
    second.type->character = 10;
    assert(!findAttackTarget(&player) && player.attack.target == &first);
    currentStage = 10;
    assert(findAttackTarget(&player) == &peer && player.attack.target == &peer);
    actorBodyCount = 0;
    assert(findAttackTarget(&peer) == &player);
    currentStage = 16;
    assert(!findAttackTarget(&player));

    reset();
    first.position = {-40, 0, -40, 1};
    second.position = {40, 0, -40, 1};
    third.position.z = 50;
    player.flags = 0x200;
    player.contact = &first;
    checkAttackContact(&player);
    assert(!player.attack.target);
    player.stateFlags = 0x100;
    checkAttackContact(&player);
    assert(player.attack.target == &first && std::fabs(player.attack.turn - pi / 4) < 0.00001f);
    player.contact = &second;
    checkAttackContact(&player);
    assert(player.attack.target == &first);
    first.health = 0;
    checkAttackContact(&player);
    assert(player.attack.target == &second && player.attack.turn < 0);
    second.health = 0.5f;
    checkAttackContact(&player);
    assert(!player.attack.target);
    third.stateFlags = 0x100;
    third.flags = 0x200;
    third.contact = &first;
    first.health = 10;
    checkAttackContact(&third);
    assert(!third.attack.target);
    third.contact = &player;
    checkAttackContact(&third);
    assert(third.attack.target == &player);

    aimPlayerAttack(&player);
    assert(player.postAction == turnAttackPositive);
    for (int i = 0; i < 4; ++i)
        player.postAction(&player);
    assert(player.postAction == idleActor && std::fabs(player.lighting.rotation.y - pi / 5) < 0.00001f);
    gameFlags = Timing50Hz;
    player.lighting.rotation.y = 0;
    list[0] = nullptr;
    aimPlayerAttack(&player);
    assert(player.postAction == turnAttackNegative);
    player.postAction(&player);
    assert(std::fabs(player.lighting.rotation.y + 0.25132743f) < 0.00001f);
    player.stateFlags = 0;
    player.postAction(&player);
    assert(player.postAction == idleActor);
    player.lighting.rotation.y = 0;
    player.stickHeading = pi;
    turnTowardStick(&player, 0.1f);
    assert(!player.lighting.rotation.y);
    player.stickHeading = 0.25f;
    turnTowardStick(&player, 0.1f);
    assert(player.lighting.rotation.y == 0.1f);
    turnTowardStick(&player, 0.2f);
    assert(player.lighting.rotation.y == 0.25f);
    player.stickHeading = -1;
    turnTowardStick(&player, 0.5f);
    assert(player.lighting.rotation.y == -0.25f);
}
