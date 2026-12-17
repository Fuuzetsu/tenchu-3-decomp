#include "combo.h"

static void combos()
{
    ActorAttachment weapon = {};
    reset();
    player.attachment = &weapon;
    player.action = 58;
    player.lighting.renderFlags = 0x300000;
    player.flags |= AnchorsSet | AttackActive;
    player.attack.timer = player.attack.step = 7;
    tesshuAttack58(&player);
    assert(player.updateAction == upperStraightCombo && player.phase == 1);
    assert(player.events == upperStraightEvents && player.animation == 114);
    assert(player.behaviorId == 6 && (player.stateFlags & 0x100));
    assert(!(player.flags & AttackActive) && !(player.lighting.renderFlags & 0x300000));
    assert(!player.attack.timer && !player.attack.step && player.attack.startBlend == 3);
    assert(player.events[2].type == FrameBeginAttack && player.events[2].frame == 18);
    assert(player.events[10].type == FrameBeginAttack && player.events[10].frame == 33);
    weapon.id = 17;
    for (int frame : {15, 16, 21, 22}) {
        player.lighting.frame = frame;
        player.movement.z = 0;
        player.updateAction(&player);
        assert(player.updateAction == upperStraightCombo && lastEvent == FrameSound);
        assert(player.movement.z == (frame == 16 ? -10 : frame == 21 ? -8 : 0));
    }
    auto saved = animations[0];
    animations[0] = {7, 3, 0};
    player.lighting.position.y = 11;
    player.flags |= AnimationEnded | 0x400000;
    player.updateAction(&player);
    assert(player.action == 3 && player.animation == 12 && player.cameraMode == 10);
    assert(!(player.flags & (AnchorsSet | 0x400000)) && !(player.stateFlags & 0x100));
    assert(std::fabs(player.lighting.position.x - 2) < 0.0001f);
    assert(std::fabs(player.lighting.position.z - 4) < 0.0001f);
    assert(player.lighting.position.y == 11 && std::fabs(player.lighting.rotation.y) == pi);
    animations[0] = saved;

    for (int id : {17, 21}) {
        reset();
        weapon.id = id;
        first.attachment = &weapon;
        first.lighting.position.y = 20;
        first.action = 58;
        tesshuAttack58(&first);
        assert(first.updateAction == alternateDoubleStrike && first.landingBlend == 53);
        assert(first.animation == 119 && first.events == alternateDoubleHit);
        first.stateFlags |= 0x200;
        first.updateAction(&first);
        assert(first.action == 58 && first.lighting.position.y == 20);
        first.flags |= AnimationEnded;
        first.updateAction(&first);
        assert(lastEvent == FrameVisibility && first.action == 3 && first.lighting.position.y == 0);

        player.attachment = &weapon;
        player.action = 59;
        tesshuAttack59(&player);
        assert(player.updateAction == alternateSingleStrike && player.landingBlend == 54);
        assert(player.animation == 118 && player.events == alternateSingleHit);
        player.stateFlags |= 0x200;
        player.flags |= AnimationEnded;
        player.updateAction(&player);
        assert(player.action == 28 && player.movement.y == 10);
    }

    ActorFrameEvent *events[8] = {};
    events[7] = tesshuQuickStrike;
    auto oldAction = actions[58];
    actions[58] = tesshuAttack58;
    activeSkills[0] = UpperStraightCombo;
    for (int frame : {17, 18, 33, 34, 40, 41, 47, 48}) {
        reset();
        weapon.id = 3;
        player.attachment = &weapon;
        player.type->character = Tesshu;
        player.type->eventLists = events;
        player.action = 59;
        tesshuAttack59(&player);
        assert(player.updateAction == tesshuSlidingStrike && player.events == events[7]);
        player.lighting.frame = frame;
        player.queuedInput = 1;
        player.updateAction(&player);
        assert(player.movement.z == (frame >= 18 && frame <= 40 ? -5 : 0));
        if (frame >= 34 && frame <= 47) {
            assert(player.action == 58 && player.updateAction == tesshuAttack58 && !player.phase);
        } else {
            assert(player.action == 59 && player.phase == 1);
            player.combatFlags |= 0x8000;
            player.flags |= AnimationEnded | 0x40;
            player.updateAction(&player);
            assert(!player.action && !player.animation && !(player.flags & 0x50));
        }
    }
    actions[58] = oldAction;
    activeSkills[0] = 0;
}
