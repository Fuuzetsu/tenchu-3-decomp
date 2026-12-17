#include "grab_action.h"
#include "camera_control.h"

unsigned inputCodes;
static int shakes, defeatVoices;
static float grabDamage;
static int hitVoice, vibrationMask;
void vibrate(int slot, short low, short high, int frames)
{
    assert((slot == 0 || slot == 1) && low == 0 && high == 100 && frames == 18);
    vibrationMask |= 1 << slot;
}
void shakeCamera(int player, int index, int type, const Vec4 *point)
{
    assert(player == -1 && index == 1 && type == 0);
    assert(point == &first.lighting.position || point == &first.stagePosition || point == &::player.lighting.position);
    ++shakes;
}
void playActorVoice(Actor *actor, int voice)
{
    if (voice == 12)
        ++defeatVoices;
    else if (voice == 8 || voice == 9 || (actor == &player && (voice == 10 || voice == 11)))
        hitVoice = voice;
    else
        assert(actor == &first && voice == 10);
}
int damageActor(Actor *target, float amount, CollisionBody *source)
{
    assert(target == &first && source == &player);
    grabDamage += amount;
    return 1;
}
int damageActor(Actor *target, float amount, CollisionBody *source, unsigned flags)
{
    if (flags == 16) {
        assert(amount == 2000 && source == &player && target->action == 53);
        target->previousHealth = target->health;
        target->health -= amount;
        return target->health < 1;
    }
    if (flags == 48) {
        assert(amount == 5 && source == (target->action == 91 ? target->effectSource : nullptr));
        target->health -= amount;
        return target->health < 1;
    }
    assert(!flags);
    return damageActor(target, amount, source);
}

static void grabPair(ActorAction holder, ActorAction held, bool pal = false, bool versus = false)
{
    reset();
    if (pal)
        gameFlags |= Timing50Hz;
    if (versus) {
        first.playerIndex = 1;
        first.category = 2;
        playerActors[1] = &first;
    }
    shakes = 0;
    first.knockdownTime = -1;
    grabDamage = 0;
    actions[73] = active;
    actions[76] = holder;
    actions[77] = held;
    player.buttons = ButtonB;
    assert(tryGrabActor(&player) && player.grabPartner == &first);
    player.updateAction(&player);
    first.updateAction(&first);
    assert(first.phase == 1 && player.phase == 1);
}

static void grabActions()
{
    animations[197].bank = 3;
    animations[197].offset = 7;
    grabPair(rikimaruGrabAction, rikimaruHeldAction);
    assert(first.partner == &player && first.animation == 193 && player.grabTimer == 120);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(player.animation == 191 && first.animation == 195);
    player.stickSpeed = 1;
    player.stickHeading = 0.1f;
    player.updateAction(&player);
    assert(player.phase == 3 && std::fabs(player.lighting.rotation.y - 0.08726647f) < 0.0001f);
    player.updateAction(&player);
    first.updateAction(&first);
    assert(first.phase == 4 && first.animation == 199);
    player.buttons = 0;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(first.phase == 5 && first.animation == 194 && player.movement.z < -1.3f);
    assert(player.cameraMode == 49 && first.shotId == 7);
    player.lighting.frame = 32;
    player.updateAction(&player);
    assert(player.partner == &first);
    player.lighting.frame = 33;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(!player.partner && lastSound == 48 && player.phase == 6);
    assert(first.flags & AttackActive);
    assert(first.damage == 5 && first.damageFlags == 0x860082 && first.impactTime == 40);
    first.flags |= AnimationEnded;
    first.updateAction(&first);
    assert(first.phase == 7 && first.postAction == stepThrownActor);
    first.postAction(&first);
    assert(std::fabs(first.dropSpeed - 7.9f) < 0.001f && !first.speedDecay);
    first.flags |= ActorLanded;
    first.landingPosition = {17, 25, 30, 1};
    first.updateAction(&first);
    assert(shakes == 1 && healthCalls == 1 && grabDamage == 10 && lastSound == 8);
    assert(!(first.flags & AttackActive) && first.phase == 8 && first.animation == 197);
    assert(first.stagePosition.x == 17 && first.stagePosition.z == 30 && first.lighting.position.y == 25);
    first.flags |= AnimationEnded;
    first.updateAction(&first);
    assert(first.phase == 10 && first.animation == 41 && first.phaseFrame == 1 && first.grabTimer == 119);

    grabPair(rikimaruGrabAction, rikimaruHeldAction, true);
    assert(player.grabTimer == 100);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    first.updateAction(&first);
    player.grabTimer = 0;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(!first.partner && player.animation == 183 && first.phase == 12);
    first.updateAction(&first);
    assert(first.action == 73 && player.damageFlags == 0x8f0002);

    for (bool pal : {false, true}) {
        for (bool versus : {false, true}) {
            grabPair(ayameGrabAction, ayameHeldAction, pal, versus);
            player.updateAction(&player);
            assert(player.partner == &first && player.animation == 189 && first.animation == 191);
            first.lighting.frame = 53;
            first.updateAction(&first);
            assert(!shakes && !grabDamage);
            first.lighting.frame = 54;
            first.updateAction(&first);
            assert(shakes == 1 && grabDamage == 10 && healthCalls == !versus);
            player.lighting.frame = 56;
            player.updateAction(&player);
            assert(!first.partner && player.phase == 3);
            first.flags |= ActorLanded | AnimationEnded;
            first.updateAction(&first);
            assert(first.phase == 3 && first.animation == 43 && first.impact.getUpAnimation == 44);
            assert(first.knockdownTime == (versus ? (pal ? 41 : 60) : (pal ? 83 : 120)));
            first.updateAction(&first);
            assert(first.phaseFrame == 1 && first.knockdownTime == -1);
            assert(first.grabTimer == (versus ? (pal ? 40 : 59) : (pal ? 82 : 119)));
        }
    }

    for (int power : {0, 1}) {
        grabPair(tesshuGrabAction, tesshuHeldAction);
        player.updateAction(&player);
        first.updateAction(&first);
        assert(player.partner == &first && first.animation == 190);
        first.enrageTime = power;
        first.flags |= AnimationEnded;
        first.updateAction(&first);
        assert(first.action == 73 && shakes == 1 && grabDamage == (power ? 31.25f : 25));
        assert(player.damageFlags == (power ? 0xe20003u : 0xa20003u));
    }
}
