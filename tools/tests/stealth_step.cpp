#include "actor_terrain.h"
#include "frame_effects.h"
#include "stealth.h"

static int skipQuads, stealthBlends, floorCalls, reachableFloor, splashSteps, landSteps;

int findStealthFloor(Actor *owner, float *height)
{
    assert(owner == &player);
    ++floorCalls;
    *height = 24;
    return reachableFloor;
}

int blendModelChannel(ModelLighting *model, int channel, int key, float duration)
{
    assert(model == &player.lighting && channel == 2);
    assert((!key && duration == 1) || (key == 4 && duration == 10));
    ++stealthBlends;
    return 1;
}

void drawScreenQuad(int depth, unsigned color, int blend, int option)
{
    if (color == 0xff808080) {
        assert(depth == 0xffffff && blend == 1 && option == 1);
        ++captureFlashes;
        return;
    }
    assert(depth == 0xffffff && color == 0x40808080 && blend == 1 && option == 1);
    ++skipQuads;
}

void splashActorEffect(Actor *owner, unsigned short spread)
{
    assert(owner == &player && spread == 2);
    ++splashSteps;
}

void playFootstep(Actor *owner, int step)
{
    assert(owner == &player && step == 7);
    ++landSteps;
}

static void startStealthStep(ActorAction action, int character = Tesshu, int actionId = 46)
{
    reset();
    skipQuads = stealthBlends = floorCalls = splashSteps = landSteps = 0;
    missionStats[0].stealthKills = 6;
    player.stealth.other = &first;
    player.stealth.animation = 93;
    player.stealth.finishAnimation = 94;
    player.stealth.turn = 0.25f;
    player.type->character = character;
    player.action = actionId;
    first.action = actionId + 1;
    player.updateAction = action;
    player.lighting.viewDetail[0] = player.lighting.viewDetail[1] = 1;
    player.appearanceTimer = 20;
    player.stagePosition.y = -10;
    first.lighting.position = first.position;
    action(&player);
    assert(player.phase == 1 && player.partner == &first && first.partner == &player);
    assert(player.lighting.position.z == first.position.z && player.behaviorId == 6);
    assert(!player.lighting.viewDetail[0] && !player.lighting.viewDetail[1]);
    assert(missionStats[0].stealthKills == 7 && !player.appearanceTimer);
    action(&player);
    assert(player.phase == 2 && player.cameraMode == 49 && (player.stateFlags & 64));
}

static void stealthSteps()
{
    for (int mode : {0, 1, 2}) {
        startStealthStep(tesshuAirStealth);
        assert(player.animation == 94 && player.shotId == 4 && player.preAction == idleActor);
        assert(player.postAction == idleActor && !player.stealth.turn);
        first.lighting.position.y = 90;
        player.updateAction(&player);
        assert(player.phase == 2 && lastEvent == FrameNegative && player.updateAction == tesshuAirStealth);
        assert(tesshuAirEvents[1].type == FrameXRay && tesshuAirEvents[1].value == 6);
        if (mode == 0)
            player.pressedButtons = ButtonB;
        else {
            first.lighting.position.y = mode == 1 ? 91 : -91;
            player.stateFlags |= 0x200;
        }
        lastEvent = 0;
        player.updateAction(&player);
        assert(!lastEvent && !player.phase && player.updateAction == finishSkippedStealth);
        assert(!skipQuads && player.partner == &first);
        if (mode == 2)
            first.stateFlags = 0x200;
        player.buttons = mode ? LeftTrigger : 0;
        reachableFloor = mode == 1;
        for (int frame = 1; frame <= 3; ++frame) {
            player.updateAction(&player);
            assert(skipQuads == frame && player.phase == (frame == 3 ? 2 : 1));
            assert(!player.partner && !first.partner && stealthBlends == 1);
        }
        assert(floorCalls == (mode != 0) && player.lighting.position.y == (mode == 1 ? 24 : -10));
        if (mode == 2)
            assert(first.action == 47 && first.stateFlags == 0x200);
        else
            assert(first.action == 24 && first.stateFlags == 0x80 && first.animation == 216);
        player.updateAction(&player);
        assert(!(player.stateFlags & 64) && player.phase == 3);
        player.updateAction(&player);
        assert(player.action == (mode == 0 ? 0 : mode == 1 ? 16 : 28));
    }
    auto saved = animations[0];
    animations[0] = {7, 3, 0};
    for (auto action : {tesshuAirStealth, stepAirStealth, stepGroundStealth}) {
        startStealthStep(action);
        if (action == stepAirStealth) {
            action(&player);
            assert(player.phase == 2 && (player.stateFlags & 0x200));
            assert(!splashSteps && !landSteps);
            player.stagePosition.y = -2;
            player.flags |= AnimationEnded;
            action(&player);
            assert(player.phase == 4 && player.animation == 94 && !(player.stateFlags & 0x200));
            assert(splashSteps == 1 && landSteps == 1);
        }
        player.stealth.restoreHeading = 1;
        player.flags |= AnimationEnded;
        player.pressedButtons = ButtonB;
        action(&player);
        assert(player.updateAction == action && !(player.stateFlags & 64) && player.partner);
        action(&player);
        assert(!player.partner && !first.partner && player.action == 3 && !skipQuads);
        assert(player.cameraMode == 10 && stealthBlends == (action != tesshuAirStealth));
        assert(missionStats[0].stealthKills == 7);
    }
    animations[0] = saved;
    missionStats[0].stealthKills = 0;
}
