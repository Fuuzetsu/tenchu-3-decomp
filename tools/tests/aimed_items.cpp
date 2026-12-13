#include "weapon_effects.h"

// Arrows use the effect pool instead of the world item pool. Capture
// the selected preset, launch joint and calculated world target here.
static WeaponEffect arrow;
static int arrows;
WeaponEffect *allocateWeaponEffect(int preset, unsigned short joint, ModelLighting *model, Actor *owner)
{
    assert(preset == 25 && model == &actor.lighting && owner == &actor);
    ++arrows;
    arrow = {};
    arrow.joint = joint;
    return &arrow;
}

struct AimedItem {
    short id;
    ActorAction use;
};

static const AimedItem aimed[] = {
    {5, useShuriken}, {6, useNeedle}, {25, useMagazine}, {30, usePinwheel},
    {7, useBlowpipe}, {18, useFireArrow}
};

static void checkLowThrows()
{
    for (const auto &test : aimed) {
        for (int hz : {50, 60}) {
            for (bool cancel : {false, true}) {
                selectForUse(test.id, test.use);
                arrows = 0;
                gameFlags = hz == 50 ? Timing50Hz : 0;
                actor.stateFlags = 0x20000000;
                primaryCamera->target = {0, 0, -10, 1};
                assert(useActorItem(&actor));
                assert(actor.phase == 1 && actor.cameraMode == 41 && markers == 1);
                for (int frame = 0; frame < hz/6; ++frame)
                    actor.updateAction(&actor);
                assert(actor.phase == 1 && actor.itemMotion.aimTime == hz/6);
                actor.updateAction(&actor);
                assert(actor.phase == 2 && !actor.interactionItem && !itemManager->count);
                if (cancel) {
                    actor.recentButtons = LeftTrigger;
                    actor.updateAction(&actor);
                    assert(actor.phase == 4 && actor.itemMotion.aimTime == hz/6);
                    assert(actor.bag.slots[0].count == 2 && !itemManager->count && !arrows);
                } else {
                    actor.buttons = 0;
                    actor.updateAction(&actor);
                    assert(actor.phase == 3 && viewOverride == 2);
                    for (int frame = 0; frame <= hz/6; ++frame)
                        actor.updateAction(&actor);
                    assert(actor.phase == 3 && !itemManager->count && !arrows);
                    actor.updateAction(&actor);
                    assert(actor.phase == 4 && !actor.itemMotion.aimTime);
                    if (test.id == 18) {
                        assert(arrows == 1 && arrow.joint == 1 && arrow.flags == 2);
                        assert(arrow.target.x == 77 && arrow.target.y == 88 && arrow.target.z == -1901);
                    } else {
                        auto *item = actor.interactionItem;
                        assert(item && item->spawnMode == 3);
                        assert(item->category == ItemCodeBase + (test.id == 7 ? 55 : test.id));
                        releaseWorldItem(item);
                    }
                }
                while (actor.itemMotion.aimTime < hz/3)
                    actor.updateAction(&actor);
                assert(actor.action == 90);
                actor.updateAction(&actor);
                assert(actor.action == 8 && actor.phase == 13 && actor.cameraMode == 9);
                assert(actor.stateFlags == 0x20000000 && !(actor.flags & 0x100));
            }
        }
    }
}

static void checkStandingThrows()
{
    for (auto test : aimed) {
        bool bow = test.id == 18, pipe = test.id == 7;
        int mode = bow ? 39 : pipe ? 38 : 37;
        int ready = bow ? 202 : pipe ? 200 : 103;
        for (int model : {5, 6, 9}) {
            for (bool cancel : {false, true}) {
                selectForUse(test.id, test.use);
                actor.animations[ready + 1].modelId = model;
                arrows = 0;
                viewState = 2;
                primaryCamera->target = {0, 0, -100, 1};
                int hz = model == 5 ? 50 : 60;
                gameFlags = hz == 50 ? Timing50Hz : 0;
                assert(useActorItem(&actor));
                assert(actor.phase == 1 && actor.animation == ready && actor.stateFlags == 16);
                auto *held = actor.interactionItem;
                if (!bow) {
                    assert(held && held->category == ItemCodeBase + test.id);
                    setupWorldItem(held);
                    held->joint = 7;
                }
                for (int frame = 0; frame <= hz/12; ++frame)
                    actor.updateAction(&actor);
                assert(actor.phase == 1 && !markers);
                actor.updateAction(&actor);
                assert(actor.phase == 2 && actor.cameraMode == mode && markers == 1);
                if (cancel) {
                    actor.recentButtons = ButtonX;
                    actor.buttons |= WhiteButton;
                    actor.updateAction(&actor);
                    assert(actor.phase == (pipe ? 7 : 6) && viewOverride == 2);
                    assert(!actor.interactionItem && (bow || (held->flags & RetireItem)));
                    assert(actor.bag.slots[0].count == 2 && !arrows);
                } else {
                    actor.flags |= AnimationEnded;
                    actor.updateAction(&actor);
                    actor.updateAction(&actor);
                    assert(actor.phase == 3 && actor.animation == ready);
                    actor.buttons = 0;
                    actor.updateAction(&actor);
                    assert(actor.phase == 4 && actor.animation == ready + 1 && viewOverride == 2);
                    int release = bow ? (model == 6 ? 0 : 10) : pipe ? (model == 6 ? 25 : 12) :
                                  model == 9 ? 15 : model == 6 ? 12 : 14;
                    assert(actor.itemMotion.releaseFrame == release);
                    if (pipe) {
                        auto *dart = actor.itemMotion.dart;
                        assert(dart != held && dart->category == ItemCodeBase + 55);
                        setupWorldItem(dart);
                        dart->joint = 7;
                    }
                    if (release) {
                        actor.lighting.frame = release - 1;
                        actor.updateAction(&actor);
                        assert(actor.phase == 4 && !arrows);
                    }
                    actor.lighting.frame = release;
                    actor.updateAction(&actor);
                    assert(actor.phase == 5);
                    if (bow) {
                        assert(arrows == 1 && arrow.joint == 9 && actor.itemMotion.arrow == &arrow);
                        assert(arrow.target.x == 11 && arrow.target.y == 12 && arrow.target.z == -987);
                        assert(actor.lighting.renderFlags & 0x20000000);
                    } else if (pipe) {
                        assert(held->flags & ItemConsumed);
                        assert(actor.itemMotion.dart->action == itemDefinitions[55].actions[ItemReleased]);
                    } else {
                        assert(held->action == itemDefinitions[test.id].actions[ItemReleased]);
                    }
                }
                actor.flags |= AnimationEnded;
                actor.updateAction(&actor);
                assert(actor.action == 3);
                while (itemManager->first)
                    releaseWorldItem(itemManager->first);
            }
        }
    }
}

static void checkSpreadAndGun()
{
    viewState = 1;
    for (int id : {23, 27}) {
        for (int model : {5, 6, 9}) {
            selectForUse(id, useSpreadShot);
            actor.animations[104].modelId = model;
            assert(useActorItem(&actor));
            auto *group = actor.spread;
            assert(group->owner == &actor && group->needles == (id == 27));
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            int frame = model == 6 ? 12 : model == 9 ? 16 : 14;
            assert(actor.animation == 104 && actor.phase == 2 && viewOverride == 2);
            actor.lighting.frame = frame - 1;
            actor.updateAction(&actor);
            assert(!(group->flags & ItemTriggered));
            ++actor.lighting.frame;
            actor.updateAction(&actor);
            assert(group->flags & ItemTriggered);
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(actor.action == 3 && !(actor.flags & 0x100));
            releaseWorldItem(group);
        }
    }

    selectForUse(26, useBambooGun);
    assert(useActorItem(&actor));
    auto *gun = actor.interactionItem;
    gun->flags |= ItemCulled;
    assert(actor.animation == 219 && actor.phase == 1);
    actor.lighting.frame = 20;
    actor.updateAction(&actor);
    assert(gun->flags & ItemCulled);
    ++actor.lighting.frame;
    actor.updateAction(&actor);
    assert(!(gun->flags & ItemCulled) && actor.phase == 2 && viewOverride == 2);
    actor.flags |= AnimationEnded;
    actor.updateAction(&actor);
    assert(actor.animation == 220 && actor.phase == 3);
    jointFourY = 12;
    actor.stagePosition = {9, 3, -1, 1};
    impacts = 0;
    actor.lighting.frame = 2;
    actor.updateAction(&actor);
    auto *shot = static_cast<WorldItem *>(itemManager->first);
    assert(actor.phase == 4 && shot->category == ItemCodeBase + 54 && (gun->flags & ItemConsumed));
    assert(shot->position.x == 9 && shot->position.y == 12 && shot->position.z == -1);
    assert(!impacts);
    actor.lighting.frame = 8;
    actor.updateAction(&actor);
    assert(impacts == 1 && actor.phase == 5 && (gun->flags & RetireItem));
    actor.flags |= AnimationEnded;
    actor.updateAction(&actor);
    assert(!actor.interactionItem && actor.action == 3);
    releaseWorldItem(shot);
    releaseWorldItem(gun);
}

static void checkAimedItems()
{
    checkLowThrows();
    checkStandingThrows();
    checkSpreadAndGun();
    assert(!itemManager->count);
}
