#include "bs04_actions.h"
#include "bs03_actions.h"
#include "bs10_actions.h"
#include "ground_effects.h"

static int captureDust;
Task *createColoredDust(Vec4 *position, unsigned color)
{
    assert(position->x == player.lighting.position.x + 3);
    assert(position->y == player.lighting.position.y + 7 && color == 0x303030);
    ++captureDust;
    return nullptr;
}

static void bs03Strikes()
{
    assert(bs03Events[7] == bs10SlideEvents && !bs03Events[17]);
    reset();
    enemyMode = 0;
    roll = 74;
    readBs03Guard(&player);
    assert(player.buttons == ButtonB);
    roll = 75;
    readBs03Guard(&player);
    assert(!player.buttons);
    enemyMode = 1;
    roll = 0;
    player.buttons = ButtonX;
    readBs03Guard(&player);
    assert(!player.buttons);
    enemyMode = 0;
    struct Attack { ActorAction run; int animation, slot; };
    const Attack strikes[] = {
        {bs03Special, 116, 8}, {bs03Strike, 117, 9}, {bs03Attack59, 118, 10},
        {bs03Attack57, 119, 11}, {bs03Attack58, 85, 0}
    };
    for (auto strike : strikes) {
        reset();
        player.type->eventLists = bs03Events;
        lastTrack = nullptr;
        strike.run(&player);
        assert(player.animation == strike.animation && (player.combatFlags & InhibitPatrolAction));
        if (strike.run == bs03Strike) {
            assert(!lastTrack && player.phase == 1);
            strike.run(&player);
        }
        assert(lastTrack == (strike.slot ? bs03Events[strike.slot] : bs03Attack58Events));
        player.flags |= AnimationEnded;
        strike.run(&player);
        assert(player.action == 3 && !(player.combatFlags & InhibitPatrolAction));
    }
}

static void bs03Pairs()
{
    bs03Strikes();
    for (bool versus : {false, true}) {
        grabPair(bs03Grab, bs03Held, false, versus);
        bs03Grab(&player);
        bs03Held(&first);
        assert(first.animation == 190 && player.shotId == 32 && lastSound == 67);
        first.flags |= AnimationEnded;
        bs03Held(&first);
        assert(first.phase == 3);
        bs03Held(&first);
        assert(first.movement.y == 10 && !grabDamage);
        first.flags |= ActorLanded;
        first.landingPosition.y = 17;
        landings = vibrationMask = 0;
        duelPair = true;
        bs03Held(&first);
        duelPair = false;
        assert(first.animation == 191 && first.lighting.position.y == 17);
        assert(landings == 1 && grabDamage == 20 && shakes == 1 && hitVoice == 9);
        assert(vibrationMask == (versus ? 2 : 0));
        first.flags |= AnimationEnded;
        bs03Held(&first);
        assert(first.phase == 5 && first.animation == 41);
        player.flags |= AnimationEnded;
        bs03Grab(&player);
        assert(!player.partner && player.action == 3);
    }

    grabPair(bs03Grab, bs03Held);
    bs03Held(&first);
    player.action = 3;
    bs03Held(&first);
    assert(first.phase == 13);
    bs03Held(&first);
    assert(first.action == 73 && player.damageFlags == 0x8f0002);

    for (int path : {0, 1, 2}) {
        reset();
        player.shotSubject = &first;
        first.shotTarget = first.grabPartner = &player;
        first.sharedAnimations = player.animations;
        player.action = 38;
        first.action = 39;
        bs03Capture(&player);
        bs03CaptureVictim(&first);
        bs03CaptureVictim(&first);
        assert(first.animation == 87 && player.shotId == 32 && first.shotId == 34);
        if (path == 2) {
            player.action = 3;
            bs03CaptureVictim(&first);
            assert(first.phase == 100);
            bs03CaptureVictim(&first);
            assert(first.action == 73 && player.damageFlags == 0x8f0002);
            continue;
        }
        first.statusFlags = path;
        grabDamage = 0;
        int count = 0;
        const int frames[] = {74, 189, 359, 425};
        for (ActorFrameEvent *event = bs03CaptureEvents; event->type != FrameEnd; ++event) {
            if (event->type != FrameParamCallback)
                continue;
            assert(count < 4 && event->frame == frames[count++]);
            auto callback = (ActorParamAction)(unsigned long)event->value;
            assert(callback == damageShotSubject);
            callback(&player, &event->param);
        }
        assert(count == 4 && grabDamage == (path ? 28 : 40));
        captureDust = landings = 0;
        player.lighting.frame = 398;
        bs03Capture(&player);
        assert(captureDust == 2 && lastTrack == bs03CaptureEvents);
        first.lighting.frame = 480;
        first.flags |= AnimationEnded;
        bs03CaptureVictim(&first);
        assert(landings == 1 && first.animation == 43);
        player.lighting.frame = 481;
        player.flags |= AnimationEnded;
        bs03Capture(&player);
        assert(player.action == 3 && !player.partner);
    }
}

static void bs04Pairs()
{
    for (bool versus : {false, true}) {
        grabPair(bs04Grab, bs04Held, false, versus);
        player.type->eventLists = bs04Events;
        bs04Grab(&player);
        bs04Held(&first);
        assert(first.animation == 190 && first.shotId == 32 && lastTrack == bs04Events[9]);
        landings = vibrationMask = 0;
        duelPair = true;
        first.flags |= AnimationEnded;
        bs04Held(&first);
        assert(first.phase == 3);
        first.flags |= ActorLanded;
        bs04Held(&first);
        assert(first.animation == 191 && first.phase == 4 && shakes == 1 && grabDamage == 15);
        first.flags |= AnimationEnded;
        bs04Held(&first);
        assert(first.animation == 192 && first.phase == 5 && first.movement.y == 2);
        first.flags |= ActorLanded | AnimationEnded;
        bs04Held(&first);
        assert(first.animation == 193 && first.phase == 6 && shakes == 2 && grabDamage == 15);
        assert(landings == 2 && !vibrationMask);
        duelPair = false;
        first.flags |= AnimationEnded;
        bs04Held(&first);
        assert(first.phase == 7 && first.animation == 41);
        player.flags |= AnimationEnded;
        bs04Grab(&player);
        assert(!player.partner && player.action == 3);
    }
}
