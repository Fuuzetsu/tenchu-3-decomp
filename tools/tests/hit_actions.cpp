#include "arrow_fire.h"
#include "character.h"
#include "equipment.h"
#include "hit_action.h"
#include "replay_effects.h"
#include "test_vectors.h"

unsigned short activeSkills[2];
static int cutJoint, cutType, blows, burns, sparks, noiseCount, puppetHits;

void createCutEffect(Actor *actor, ModelLighting *model, unsigned short joint, Vec4 *direction, short flags)
{
    assert(model == &actor->lighting);
    if (holdCutActive) {
        assert(actor == &first && joint == holdJoint && !flags);
        assert(direction->z == (drainSource ? drainSource : &player)->position.z - first.position.z);
        ++captureCuts;
    } else if (bs02CaptureActive) {
        assert(actor == &first && joint == 16 && flags == 2);
        assert(direction->z == (captureCuts ? first.position.z - player.position.z : 1));
        ++captureCuts;
    } else {
        assert(std::fabs(dotXYZ(direction, direction) - 1) < 0.0001f);
    }
    cutJoint = joint;
    cutType = flags;
}
void applyTimedEffect(Actor *owner, short duration, short delay, unsigned char flags, Actor *source)
{
    assert(duration == 20 && !delay && flags == 2 && source == owner->lastAttacker);
    ++puppetHits;
}
void recordNoise(const Vec4 *p, float range)
{
    assert(p == &player.stagePosition && range == 6250000);
    ++noiseCount;
}
Task *startBurning(ModelLighting *model) { ++burns; return nullptr; }
Task *createBlowEffect(Vec4 *, ModelLighting *model)
{
    assert(model == &player.lighting);
    ++blows;
    return nullptr;
}
void createGunHit(Vec4 *) { ++sparks; }

static int arrowFires;
ArrowFire *startArrowFire(ModelLighting *model, float seconds, short side)
{
    assert(model == &first.lighting && seconds == 3 && !side);
    ++arrowFires;
    return nullptr;
}

static void resetHit()
{
    reset();
    actions[71] = flinchAction;
    actions[72] = proneHitAction;
    actions[103] = ukemiAction;
    actions[104] = ukemiRollAction;
    activeSkills[0] = 0;
    vibrationMask = hitChannels = cutJoint = hitVoice = noiseCount = puppetHits = 0;
    first.knockdownTime = -1;
}

static void hitActions()
{
    resetHit();
    int expected[] = {3, 31, 15, 4, -1, 37, 15, 17, 3127, -1, 3, -1, 31, -1, -1, -1};
    for (int kind = 0; kind < 16; ++kind) {
        lastSound = -1;
        player.damageFlags = kind << 16;
        playHitEffects(&first, &player, 9);
        assert(lastSound == expected[kind] && cutJoint == 9 && !cutType);
    }
    assert(sparks == 1);
    player.damageFlags = 0xe10001;
    playHitEffects(&first, &player, 9);
    assert(burns == 1 && blows == 1 && lastSound == 32);
    first.action = 23;
    player.damageFlags = 8;
    playHitEffects(&first, &player, 9);
    assert(cutJoint == 10 && cutType == 1 && lastSound == 1);
    first.lighting.modelId = 43;
    playHitEffects(&first, &player, 9);
    assert(lastSound == 3566);

    CollisionBody flame = {};
    flame.category = 12000;
    countFlameHit(&first, &flame);
    countFlameHit(&first, &player);
    countFlameHit(&first, &flame);
    assert(first.flameHits == 2);
    countFlameHit(&first, nullptr);
    assert(!first.flameHits);
    vibrateAttacker(&peer);
    assert(!vibrationMask);
    gameFlags |= SplitScreen;
    vibrateAttacker(&peer);
    assert(vibrationMask == 2);

    for (int group : {1000, 3400}) {
        for (int location : {0, 1, 2}) {
            resetHit();
            first.category = group;
            first.combatFlags = 0x8000;
            player.stateFlags = 0x100;
            player.type->character = group == 3400 ? 5 : 0;
            player.segmentEnd.y = location == 2 ? -31 : -30;
            player.position.z = location == 0 ? -80 : 0;
            applyHitReaction(&first, &player, 0x1000101);
            assert(first.action == 71 && first.impact.source == &player);
            first.updateAction(&first);
            assert(vibrationMask == 1 && healthCalls == 1 && hitChannels == 2 && hitVoice == 9);
            assert(first.lighting.slowFrames == 4 && player.lighting.slowFrames == 4);
            assert(player.cameraMode == 49 && player.shotSubject == &first && player.shotTarget == &player);
            assert(player.shotId == (group == 3400 ? 25 : 6));
            assert((player.lighting.renderFlags & 0x2000000) && puppetHits == (group == 1000));
            assert(first.animation == (group == 3400 ? 25 : 34) - location);
            assert(first.landingBlend == (group == 3400 ? 62 : 65) - location);
            assert(cutJoint == (location == 1 ? 20 : 9) && first.phase == 1);
            assert(first.slideSpeed == (location ? -9 : 9) * 0.87f);
            first.flags |= AnimationEnded;
            for (int i = 0; i < 15; ++i)
                first.updateAction(&first);
            assert(first.phase == 2 && (first.combatFlags & TargetVisible));
            first.updateAction(&first);
            assert(first.action == 0);
        }
    }
    for (int location : {0, 1, 2}) {
        resetHit();
        actions[83] = fireArrowHitAction;
        gameFlags = location ? Timing50Hz : 0;
        first.impact.source = first.lastAttacker = &player;
        first.combatFlags = 0x8000 | (location ? 0x40000000 : 0);
        player.segmentEnd.y = location == 2 ? -31 : -30;
        setActorAction(&first, 83);
        first.updateAction(&first);
        assert(first.phase == 1 && first.animation == 34 - location);
        assert(cutJoint == (location == 1 ? 20 : 9) && hitVoice == 9 && arrowFires == location + 1);
        int delay = location ? 8 : 10;
        for (int i = delay; i; --i) {
            assert(first.impact.reactionDelay == i && first.phase == 1);
            first.updateAction(&first);
        }
        assert(first.phase == 2 && (first.combatFlags & TargetVisible));
        first.flags |= AnimationEnded;
        first.updateAction(&first);
        assert(first.phase == 3 && first.animation == 215);
        first.flags |= AnimationEnded;
        first.updateAction(&first);
        assert(first.action == 0 && !(first.stateFlags & 0x1000));
    }
    for (int kind : {5, 13}) {
        resetHit();
        applyHitReaction(&first, &player, kind << 16);
        first.updateAction(&first);
        assert(first.animation == (kind == 5 ? 55 : 215) && first.landingBlend == (kind == 5 ? 66 : 79));
        assert(!first.slideSpeed && (first.flags & AnchorsSet));
    }
    for (int side : {0, 1}) {
        resetHit();
        first.impact.knockedDown = side;
        first.impact.drift = 0.5f;
        first.lighting.rotation.y = 0;
        applyHitReaction(&first, &player, 8);
        first.updateAction(&first);
        assert(first.animation == 45 + side && first.impact.getUpAnimation == 42 + 2 * side);
        assert(first.lighting.rotation.y == 0.5f && hitVoice == 8 && lastSound == 4);
        first.flags |= AnimationEnded;
        first.updateAction(&first);
        assert(first.phaseFrame == 3 && first.animation == 42 + 2 * side && lastEvent == FrameChooseSound);
    }

    for (int character : {Rikimaru, Ayame, Tesshu}) {
        for (int frame : {16, 17}) {
            resetHit();
            player.type->character = character;
            player.stickHeading = character == Ayame ? pi : 0;
            applyHitReaction(&player, &first, 0);
            player.updateAction(&player);
            assert(noiseCount == 1 && player.impact.reactionDelay == 15);
            player.recentButtons = LeftTrigger;
            assert(!canUseUkemi(&player));
            activeSkills[0] = Ukemi;
            assert(canUseUkemi(&player) && !canRollFromFall(&player));
            player.lighting.frame = frame;
            player.updateAction(&player);
            if (frame > 16) {
                assert(player.action == 71 && player.impact.reactionDelay == 14);
                continue;
            }
            assert(player.action == 103 && player.preAction == idleActor && !player.impact.reactionDelay);
            player.updateAction(&player);
            assert(player.animation == 237 && player.slideSpeed == (character == Ayame ? 12 : -12));
            assert(player.damageGrace == 30 && player.events[0].frame == (character == Ayame ? 4 : 1));
            player.flags |= AnimationEnded;
            player.updateAction(&player);
            assert(player.action == 3 && !(player.lighting.motionFlags & 1));
        }
        for (int reverse : {0, 1}) {
            for (int state : {0, 0x20000, 0x2000000}) {
                resetHit();
                gameFlags |= Timing50Hz;
                player.type->character = character;
                player.stateFlags = state;
                activeSkills[0] = Ukemi;
                player.buttons = LeftTrigger;
                player.impact.knockedDown = reverse;
                assert(!canUseUkemi(&player) && tryUkemiRoll(&player));
                player.updateAction(&player);
                assert(player.damageGrace == 25 && player.animation == 238 + reverse);
                assert(player.slideSpeed == (reverse ? 1 : -1) * (state == 0 ? 15 : state == 0x20000 ? 20 : 10));
                assert(player.events[0].value == 65 && player.events[1].value == (character == Tesshu && reverse ? 33 : 24));
                player.flags |= AnimationEnded;
                player.updateAction(&player);
                assert(player.action == 3 && std::fabs(player.lighting.rotation.y) == (reverse ? pi : 0));
            }
        }
    }
}
