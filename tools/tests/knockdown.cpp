#include "knockdown.h"

int enemyMode;
unsigned missionFlags;
static int defeatChannels, channels, hitChannels, guardChannels, stoppedChannels;

void playModelChannel(ModelLighting *model, int channel, int sequence, int option)
{
    if ((model->flags & 0x80080) == 0x80080 && sequence == 2 && channel == option) {
        assert(channel == defeatChannels % 2);
        ++defeatChannels;
        return;
    }
    if (!option) {
        assert(channel == 1 - stoppedChannels && sequence == channel * 2);
        ++stoppedChannels;
        return;
    }
    if (channel == 1 && sequence == 3) {
        assert(option == 1);
        ++guardChannels;
        return;
    }
    if (sequence == 3 || sequence == 5) {
        assert(channel == hitChannels % 2 && channel * 2 + 3 == sequence && option == 1);
        ++hitChannels;
        return;
    }
    assert(channel == channels % 2 && channel + 1 == sequence && option == 1);
    ++channels;
}

static void knockdown()
{
    reset();
    actorBodyCount = 2;
    first.position.z = -30;
    second.position.z = -60;
    assert(!findGetUpTarget(&player));
    second.position.z = -20;
    assert(findGetUpTarget(&player) == &second);
    currentStage = 10;
    assert(findGetUpTarget(&player) == &peer);
    assert(findGetUpTarget(&peer) == &player);
    currentStage = 0;
    actorBodyCount = 1;
    first.position.z = -600;
    assert(!findGetUpTarget(&player));
    first.position.z = -599;
    assert(findGetUpTarget(&player) == &first);

    for (int anim : {42, 44}) {
        for (bool pal : {false, true}) {
            reset();
            if (pal)
                gameFlags |= Timing50Hz;
            animations[anim].offset = anim == 42 ? 37 : 38;
            player.impact.getUpAnimation = anim;
            player.knockdownTime = 2;
            player.flags = AnimationEnded;
            playerKnockdown(&player);
            assert(player.phaseFrame == 1 && player.enemyDelay == 1 && player.knockdownTime == -1);
            playerKnockdown(&player);
            assert(player.phaseFrame == 3 && player.animation == anim && (player.flags & AnchorsSet));
            assert(player.events[0].frame == (anim == 42 ? 37 : 16) && player.events[0].value == 24);
            actorBodyCount = 1;
            first.position = {100, 0, 0, 1};
            player.lighting.lastFrame = 200;
            player.lighting.motionFrame = 140;
            player.buttons = RightTrigger;
            playerKnockdown(&player);
            assert(!player.lighting.rotation.y);
            player.lighting.motionFrame = 141;
            playerKnockdown(&player);
            assert(std::fabs(std::fabs(player.lighting.rotation.y) - (pal ? 0.1256637f : 0.10471976f)) < 0.0001f);
            player.buttons = 0;
            player.recentButtons = ButtonX;
            player.stickSpeed = 2;
            player.stickHeading = 0.5f;
            player.lighting.frame = anim == 42 ? 80 : 116;
            playerKnockdown(&player);
            assert(!player.action && lastEvent == FrameSound);
            ++player.lighting.frame;
            playerKnockdown(&player);
            assert(player.action == 60 && player.lighting.rotation.y == 0.5f);
        }
    }

    for (bool pal : {false, true}) {
        reset();
        channels = 0;
        if (pal)
            gameFlags |= Timing50Hz;
        for (Actor *actor : {&player, &first}) {
            actor->impact.getUpAnimation = 44;
            actor->knockdownTime = 0;
            actor->alertState = 4;
            actor->behaviorTimer = 90;
            actor->hoverOffset = 100;
            actor->combatFlags = Hovering | 0x8000;
            actor->flags = AnimationEnded | 0x400000;
            actor->flameHits = 4;
            actor->enemyTarget = &second;
            second.position.x = -100;
            ActorAction step = actor == &player ? playerKnockdown : enemyKnockdown;
            step(actor);
            assert(actor->phaseFrame == 3 && actor->animation == 44 && !(actor->flags & 0x400000));
            if (actor == &first)
                assert(!actor->hoverOffset && (actor->combatFlags & TargetVisible));
            actor->flags |= AnimationEnded;
            step(actor);
            assert(actor->action == 0 && actor->grabGrace == (pal ? 50 : 60));
            assert(!actor->flameHits && !(actor->flags & ActorInEvent));
        }
        assert(player.damageGrace == (pal ? 10 : 12) && !first.damageGrace);
        assert(first.hoverOffset == 100 && first.alertState == 2 && !first.behaviorTimer && channels == 4);
        assert(player.alertState == 4 && player.behaviorTimer == 90);
    }
    for (int character : {0, 95, 100, 103}) {
        reset();
        defeatVoices = 0;
        player.type->character = character;
        player.health = 0;
        player.impact.getUpAnimation = 44;
        playerKnockdown(&player);
        assert(player.action == 24 && player.animation == 216 && player.shotId == 50);
        assert(player.cameraMode == (character ? 0 : 49) && defeatVoices == 1);
    }
    for (int category : {8999, 9000, 9200, 9201}) {
        reset();
        defeatVoices = 0;
        first.category = category;
        first.health = 0;
        enemyKnockdown(&first);
        assert(first.action == 24 && first.animation == 217 && first.shotId == 51 && first.cameraMode == 49);
        assert((first.changeFlags & 64) && defeatVoices == (category == 8999 || category == 9201));
        first.enemyTarget = &player;
        int voices = defeatVoices;
        enemyKnockdown(&first);
        assert(defeatVoices == voices);
        first.changeFlags &= ~64;
        enemyKnockdown(&first);
        assert(defeatVoices == voices + 1);
    }
}
