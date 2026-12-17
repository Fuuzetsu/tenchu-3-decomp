#include "actor_contact.h"
#include "arrow_fire.h"
#include "attack_selection.h"
#include "audio.h"
#include "enemy_behavior.h"
#include "item_actions.h"
#include "knockdown.h"
#include "player_camera.h"
#include "screen.h"
#include "test_vectors.h"
#include "test_view.h"
#include <initializer_list>

unsigned gameFlags;
static Actor actor, target;
static ActorType type;
static ActorAction actions[100], behaviors[8];
static ActorFrameEvent events[20], *lists[20], *played;
static ActionBlend blends[80];
static int roll, turns, hits, fire, dust, voice, shot, restores, volume, volumeChanges;
static int channels[2], itemCode, placed;
static WorldItem item;

static void reset(bool player = false)
{
    actor = {};
    target = {};
    actor.type = &type;
    actor.actionBlends = blends;
    type.actions = actions;
    type.behaviors = behaviors;
    for (int i = 0; i < 20; ++i)
        lists[i] = &events[i];
    type.eventLists = lists;
    actor.enemyTarget = &target;
    target.position.z = -100;
    actor.playerIndex = player ? 0 : 2;
    actor.action = 18;
    controlLocks = gameFlags = 0;
    roll = turns = hits = fire = dust = voice = shot = restores = volumeChanges = itemCode = placed = 0;
    volume = 0x3fff;
    played = nullptr;
}
int randomBelow(int limit)
{
    assert(roll >= 0 && roll < limit);
    return roll;
}
void playActorAnimation(Actor *current, int clip, int)
{
    current->animation = clip;
    current->flags &= ~AnimationEnded;
    current->lighting.frame = 0;
}
int playFrameEvents(Actor *, ActorFrameEvent *list)
{
    played = list;
    return 0;
}
void approachEnemyHeading(Actor *, float limit) { assert(limit == 1.5707964f); ++turns; }
void turnTowardTarget(Actor *) { ++turns; }
int hitPlayerBody(Actor *) { return hits; }
void playActorVoice(Actor *, int id) { voice = id; }
void playModelChannel(ModelLighting *, int channel, int sequence, int option)
{
    assert((channel == 0 || channel == 1) && option == 1);
    channels[channel] = sequence;
}
void oppositeMotionOffset(Actor *, int, float *, float *) { assert(false); }
void spawnMaterialEffect(Actor *current, const Vec4 *at)
{
    assert(at == &current->position);
    ++dust;
}
ArrowFire *startArrowFire(ModelLighting *model, float seconds, short side)
{
    assert(model == &actor.lighting && seconds == 3 && side == 1);
    ++fire;
    return nullptr;
}
void switchEnemyBehavior(Actor *current, int id, int behavior)
{
    assert(id == 34 && behavior == 18);
    current->enemyId = behavior;
}
void bindCameraSubject(short player, Actor *current, int mode, int id)
{
    assert(!player && current == &actor && mode == 49 && !(gameFlags & SplitScreen));
    shot = id;
}
void restoreCameraSubject(short player)
{
    assert(!player && !(gameFlags & SplitScreen));
    shot = 0;
    ++restores;
}
void limitMusicVolume(unsigned short left, unsigned short right)
{
    assert(left == right);
    volume = left;
    ++volumeChanges;
}
WorldItem *spawnItem(Actor *owner, int code, int mode)
{
    assert(owner == &actor && !mode && !itemCode);
    itemCode = code;
    return &item;
}
void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    assert(model == &actor.lighting && joint == 7);
    *out = {3, -75, 8, 1};
}
void placeWorldItem(WorldItem *world, const Vec4 *position)
{
    assert(world == &item && position->x == 3 && position->z == 8);
    assert(position->y == actor.position.y - 5);
    ++placed;
}

static void midpointInput()
{
    for (auto read : {readBs08Swings, readBs10Swings, readEm08Swings}) {
        reset();
        actor.lighting.lastFrame = 41;
        read(&actor);
        assert(actor.behaviorPhase == 2);
        actor.behaviorPhase = 0;
        roll = 2;
        read(&actor);
        assert(actor.behaviorPhase == 1);
        actor.lighting.motionFrame = 20;
        read(&actor);
        assert(!actor.buttons);
        actor.lighting.motionFrame = 20.5f;
        read(&actor);
        assert(actor.buttons == ButtonX && actor.behaviorPhase == 2);
        actor.buttons = 0;
        actor.animation = read == readEm08Swings ? 118 : 117;
        read(&actor);
        assert(actor.behaviorPhase == 3);
        roll = 0;
        read(&actor);
        read(&actor);
        assert(actor.behaviorPhase == 5 && actor.buttons == ButtonX && turns == 7);
        actor.behaviorPhase = 3;
        roll = 1;
        actor.buttons = 0;
        read(&actor);
        assert(!actor.buttons && actor.behaviorPhase == 5);
    }
}

static void bs08Moves()
{
    reset();
    int list = 8;
    for (int clip : {116, 118, 120, 121, 122, 123, 124, 125, 173, 175, 189}) {
        actor.animation = clip;
        playBs08Events(&actor);
        assert(played == lists[list++]);
    }
    actor.animation = 174;
    played = nullptr;
    playBs08Events(&actor);
    assert(!played);
    bs08Grab(&actor);
    assert(actor.animation == 189);
    actor.flags |= AnimationEnded;
    bs08Grab(&actor);
    assert(played == lists[18] && actor.action == 3);

    for (int frame : {88, 89, 97, 98}) {
        reset(true);
        bs08DirectionalAttack(&actor);
        assert(actor.animation == 121);
        actor.lighting.frame = frame;
        actor.recentButtons = ButtonA | ButtonB;
        bs08DirectionalAttack(&actor);
        assert((actor.action == 57) == (frame == 89 || frame == 97));
    }
    for (int hit : {0, 1}) {
        reset();
        bs08Attack59(&actor);
        assert(actor.animation == 122);
        for (int frame : {109, 110, 133}) {
            actor.lighting.frame = frame;
            bs08Attack59(&actor);
            assert(turns == 1 && !fire && actor.phase == 1 && played == lists[12]);
        }
        hits = hit;
        actor.lighting.frame = hit ? 136 : 134;
        bs08Attack59(&actor);
        assert(actor.phase == 2 && dust == hit && fire == !hit);
        assert(actor.animation == (hit ? 123 : 122));
        actor.flags |= AnimationEnded;
        bs08Attack59(&actor);
        assert(actor.action == 3 && !actor.stateFlags && !(actor.flags & AnchorsSet));
        assert(channels[0] == 1 && channels[1] == 2);
    }
    for (unsigned keys : {0u, (unsigned)ButtonB, (unsigned)(ButtonB | ButtonX)}) {
        reset(true);
        bs08Special(&actor);
        actor.flags |= AnimationEnded;
        actor.pressedButtons = keys;
        bs08Special(&actor);
        if (!keys) {
            assert(actor.animation == 174 && actor.stanceTime == 599);
            for (int i = 0; i < 599; ++i)
                bs08Special(&actor);
            assert(!actor.stanceTime && actor.phase == 2);
            bs08Special(&actor);
        }
        assert(actor.animation == (keys & ButtonX ? 124 : 175) && actor.phase == 3);
        actor.flags |= AnimationEnded;
        bs08Special(&actor);
        assert(actor.action == 3);
    }
}

static void bs08Items()
{
    for (int split : {0, 1}) {
        for (int choice : {-1, 0, 35, 36, 45, 46, 80, 81, 99}) {
            reset();
            gameFlags = split ? SplitScreen : 0;
            actor.position.y = -20;
            actor.targetDistance = choice < 0 ? 249 : 250;
            bs08ItemStance(&actor);
            assert(controlLocks == 29 && actor.enemyId == 18 && volume == 1);
            assert(shot == (split ? 0 : 28));
            bs08ItemStance(&actor);
            actor.flags |= AnimationEnded;
            bs08ItemStance(&actor);
            if (choice < 0) {
                assert(actor.phase == 30 && actor.animation == 124);
                hits = 1;
                bs08ItemStance(&actor);
                assert(actor.phase == 50 && shot == (split ? 0 : 25) && !controlLocks);
                assert(volume == 0x3fff);
            } else {
                assert(actor.phase == 3 && actor.animation == 174);
                actor.flags |= AnimationEnded;
                bs08ItemStance(&actor);
                assert(actor.phase == 10 && actor.animation == 176);
                roll = choice;
                for (int frame : {158, 159, 180, 181, 195, 196}) {
                    actor.lighting.frame = frame;
                    bs08ItemStance(&actor);
                    assert(!!itemCode == (frame > 158) && (voice == 22) == (frame > 180));
                    assert(placed == (frame > 195));
                }
                assert(itemCode == (choice > 80 ? 3 : choice > 45 ? 9 : choice > 35 ? 14 : 11));
                assert(!actor.interactionItem && actor.phase == 3 && controlLocks == 16);
                for (int i = 2; i <= 8; ++i) {
                    actor.flags |= AnimationEnded;
                    bs08ItemStance(&actor);
                    assert(actor.attack.holdTime == i && actor.phase == (i == 8 ? 50 : 3));
                }
                assert(actor.animation == 175 && volume == 1);
            }
            actor.flags |= AnimationEnded;
            bs08ItemStance(&actor);
            assert(actor.action == 3 && !actor.stateFlags && !controlLocks && restores == !split);
            assert(volumeChanges == 2 && volume == 0x3fff);
        }
    }
}

int main()
{
    initView();
    midpointInput();
    bs08Moves();
    bs08Items();
}
