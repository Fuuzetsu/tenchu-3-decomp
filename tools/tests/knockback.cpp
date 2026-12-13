#include "knockback.h"

static void startKnockback(bool front, bool heavy, int repeats, bool far)
{
    resetHit();
    actions[75] = knockbackAction;
    first.position = {25, 0, front ? -50.0f : 50.0f, 1};
    if (far)
        first.position.z *= 4;
    applyHitReaction(&player, &first, heavy ? 5 : 4);
    assert(player.action == 75 && player.updateAction == knockbackAction);
    player.impact.count = repeats;
    player.updateAction(&player);
    assert(player.updateAction == (heavy ? heavyKnockback : risingHit));
    assert(player.impact.landingPhase == 0 && player.stateFlags == 0x2801200);
}

static void landKnockback(int animation, int down)
{
    player.landingPosition = {15, 2, 60, 1};
    player.flags |= ActorLanded;
    scriptDraws({{320, 11}});
    player.updateAction(&player);
    assert(player.animation == animation && player.postAction == idleActor);
    assert(!(player.flags & ActorLanded) && drawIndex == drawCount);
    assert(player.stagePosition.x == 15 && player.stagePosition.z == 60 && player.lighting.position.y == 2);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    assert(player.animation == down && player.phaseFrame == 1);
    assert(player.enemyDelay == ((gameFlags & Timing50Hz) ? 24 : 29));
}

static void knockback()
{
    for (bool front : {false, true}) {
        startKnockback(front, true, 0, false);
        assert(player.phase == 1 && player.animation == (front ? 35 : 29));
        assert(player.speedDecay == (front ? -20 : 20) && hitVoice == 11);
        player.flags |= AnimationEnded;
        player.updateAction(&player);
        assert(player.phase == 2 && player.animation == (front ? 36 : 30));
        player.updateAction(&player);
        assert(player.postAction == moveHeavyKnockback && player.impact.landingPhase == 1);
        player.postAction(&player);
        assert(player.movement.y == -11 && player.dropSpeed == 10.4f);
        assert(player.speedDecay == (front ? -20 : 20) * 0.91f);
        landKnockback(front ? 37 : 31, front ? 41 : 43);

        for (bool far : {false, true}) {
            startKnockback(front, false, 0, far);
            assert(player.phase == 1 && player.animation == (front ? 187 : 188));
            float angle = headingTo(&first.position, &player.stagePosition);
            assert(angle != (int)angle && player.lighting.rotation.y == wrapAngle((int)angle + (front ? 0.0f : pi)));
            assert(player.speedDecay == (front ? 1 : -1) * (far ? 1.0f : -0.1f));
            assert(player.impact.landing == (front ? landFrontHit : landRearHit));
            player.flags |= AnimationEnded;
            player.updateAction(&player);
            assert(player.animation == 184 && player.postAction == moveFirstHit);
            player.postAction(&player);
            assert(player.movement.y == -7 && player.fallDelay == 1);
            player.fallDelay = 25;
            player.postAction(&player);
            assert(player.movement.y > 0 && (player.flags & 0x40000) && !(player.flags & ActorInEvent));
            player.flags |= AnimationEnded;
            player.updateAction(&player);
            assert(player.animation == 185);
            if (front) {
                player.flags |= AnimationEnded;
                player.updateAction(&player);
                assert(player.animation == 186);
            }
            landKnockback(front ? 37 : 28, 41);
        }
        for (int count : {1, 2, 3, 4}) {
            startKnockback(front, false, count, false);
            assert(player.animation == 184 && player.impact.landing == landRepeatHit && !hitVoice);
            assert(player.dropSpeed == (count <= 3 ? 5 - count : 3.4f));
            assert(player.postAction == moveRepeatHit && player.lighting.position.y == -34);
            gameFlags = Timing50Hz;
            player.fallDelay = 10;
            player.postAction(&player);
            assert(std::fabs(player.movement.y + player.dropSpeed - 0.012f * 12 * 12) < 0.0001f);
            player.flags |= AnimationEnded;
            for (int i = 0; i < 13; ++i)
                player.updateAction(&player);
            assert(player.animation == 185 && (player.flags & ActorInEvent));
            player.updateAction(&player);
            assert(!(player.flags & ActorInEvent));
            landKnockback(28, 41);
        }
    }
}
