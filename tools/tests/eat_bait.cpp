#include "em12_actions.h"
#include "actor_movement.h"

static int mouthKey;
void playModelChannel(ModelLighting *model, int channel, int key, int option)
{
    assert(model == &actor.lighting && channel == 1 && option == 1);
    mouthKey = key;
}

static void pickupActions()
{
    ItemManager *saved = itemManager;
    ItemManager manager = {};
    itemManager = &manager;
    for (bool low : {false, true}) {
        for (int id : {9, 32, 47}) {
            prepareUse();
            actor.playerIndex = 2;
            actor.action = 25;
            actor.bag.size = MaxCarriedTypes;
            WorldItem item = {}, other = {}, spare = {};
            other.category = item.category = ItemCodeBase + id;
            spare.category = ItemCodeBase + 11;
            manager.last = &other;
            other.prev = &spare;
            actor.interactionItem = &item;
            actor.stateFlags = low ? 0x20000000 : 2;
            actor.buttons = id == 32 ? LeftTrigger : 0;
            selectPickup(&actor);
            assert(actor.phase == 1 && actor.updateAction == (low ? lowPickup : standingPickup));
            if (low) {
                for (int i = 0; i < 28; ++i)
                    lowPickup(&actor);
            } else {
                assert(actor.animation == 50 && blendFrames == 8);
                actor.lighting.frame = 27;
                standingPickup(&actor);
                ++actor.lighting.frame;
            }
            assert(actor.interactionItem == &item && actor.phase == 1);
            actor.updateAction(&actor);
            assert(!actor.interactionItem && actor.phase == 2 && lastSound == 21);
            assert(!!(actor.statusFlags & 0x80) == (id != 9));
            assert(!!(other.flags & RetireItem) == (low && id != 9));
            assert(!(spare.flags & RetireItem) && (item.flags & RetireItem));
            if (low) {
                for (int i = 0; i < 28; ++i)
                    lowPickup(&actor);
                assert(actor.phase == 2);
                lowPickup(&actor);
                assert(actor.action == 8 && actor.phase == 13);
            } else {
                actor.flags |= AnimationEnded;
                standingPickup(&actor);
                assert(actor.action == (id == 32 ? 16 : 3));
            }
        }
    }
    itemManager = saved;
    for (int category : {1, 2999, 3000, 5099, 5100}) {
        prepareUse();
        actor.category = category;
        actor.action = 70;
        actor.baitOwner = &pinTarget;
        WorldItem bait = {};
        bait.category = ItemCodeBase + 12;
        actor.interactionItem = &bait;
        durationSeen = 0;
        playerEatBait(&actor);
        actor.lighting.frame = 59;
        playerEatBait(&actor);
        assert(actor.phase == 1 && !bait.owner);
        ++actor.lighting.frame;
        playerEatBait(&actor);
        assert(actor.phase == 2 && bait.owner == &actor);
        actor.lighting.frame = 217;
        playerEatBait(&actor);
        assert(!actor.ateBait);
        actor.buttons = ButtonB;
        roll = category % 3;
        ++actor.lighting.frame;
        playerEatBait(&actor);
        assert(actor.ateBait && actor.phase == 3 && !actor.interactionItem);
        int effect = category >= 3000 && category < 5100 ? 0 : roll == 1 ? 4 : 17;
        assert(durationSeen == effect);
        actor.flags |= AnimationEnded;
        playerEatBait(&actor);
        assert(actor.action == 3 && !actor.stateFlags);
    }
}

static void checkEatingBait()
{
    pickupActions();
    for (int character : {67, 68, 69, 70, 79}) {
        prepareUse();
        actor.action = 70;
        actor.buttons = 0;
        actor.type->character = character;
        actor.baitOwner = &pinTarget;
        WorldItem bait = {};
        bait.category = ItemCodeBase + 12;
        actor.interactionItem = &bait;
        durationSeen = mouthKey = lastSound = 0;
        em12EatBait(&actor);
        assert(actor.phase == 1 && actor.animation == 52);
        actor.lighting.frame = character == 79 ? 94 : 19;
        em12EatBait(&actor);
        assert(!bait.owner);
        ++actor.lighting.frame;
        em12EatBait(&actor);
        assert(bait.owner == &actor && actor.phase == 2);
        assert(lastSound == (character == 79 ? 0xc17 : 0));
        actor.lighting.frame = character == 79 ? 174 : 213;
        em12EatBait(&actor);
        assert(!durationSeen && !actor.ateBait);
        roll = character % 3;
        ++actor.lighting.frame;
        em12EatBait(&actor);
        assert(actor.ateBait && durationSeen == (roll == 1 ? 4 : 15) && !actor.interactionItem);
        actor.buttons = ButtonB;
        em12EatBait(&actor);
        assert(!actor.action && !actor.stateFlags && !(actor.flags & AnchorsSet));
    }
    for (int character : {47, 48, 49, 51, 65, 110, 111}) {
        for (int chance : {0, 1, 2}) {
            prepareUse();
            actor.action = 70;
            actor.buttons = 0;
            actor.type->character = character;
            actor.baitOwner = &pinTarget;
            actor.flags = AnchorsSet | 64;
            WorldItem bait = {};
            bait.category = ItemCodeBase + 12;
            actor.interactionItem = &bait;
            durationSeen = mouthKey = lastSound = 0;
            bool single = character == 48 || character == 51 || character == 65 || character == 110;
            eatBaitAction(&actor);
            assert(actor.phase == 1 && actor.animation == (single ? 52 : 51));
            assert(actor.behaviorId == 8 && actor.stateFlags == 0x40000 && (actor.flags & AnchorsSet));
            actor.lighting.frame = 49;
            eatBaitAction(&actor);
            assert(!bait.owner && actor.phase == 1);
            ++actor.lighting.frame;
            eatBaitAction(&actor);
            assert(bait.owner == &actor && (bait.flags & ItemAttached) && bait.ownerAction == 70);
            if (single) {
                assert(lastSound == 0xc17 && mouthKey == 7);
            } else {
                assert(actor.phase == 2 && !mouthKey && !lastSound);
                actor.flags |= AnimationEnded;
                eatBaitAction(&actor);
            }
            assert(actor.phase == 3 && actor.animation == 52);
            actor.lighting.frame = single ? 159 : 69;
            eatBaitAction(&actor);
            assert(canEatBait(&actor) && !durationSeen && !(bait.flags & RetireItem));
            roll = chance;
            ++actor.lighting.frame;
            eatBaitAction(&actor);
            assert(!canEatBait(&actor) && durationSeen == (chance == 1 ? 4 : 15));
            assert(mouthKey == 2 && !actor.interactionItem && (bait.flags & RetireItem));
            actor.flags |= AnimationEnded;
            eatBaitAction(&actor);
            assert(!actor.stateFlags && !(actor.flags & AnchorsSet) && actor.action == 3);
        }
    }
    prepareUse();
    actor.buttons = ButtonB;
    eatBaitAction(&actor);
    assert(!actor.action && !actor.stateFlags && !(actor.flags & AnchorsSet) && !actor.ateBait);

    actor.position = {3, 9, 6, 1};
    actor.stagePosition = {2, 4, 1, 1};
    actor.lighting.origin = {1, -5, 8, 1};
    actor.lighting.position = {6, 7, -2, 1};
    alignActorToBody(&actor);
    assert(actor.stagePosition.x == 3 && actor.stagePosition.y == 9 && actor.stagePosition.z == 6);
    assert(actor.lighting.origin.x == 2 && actor.lighting.origin.y == 0 && actor.lighting.origin.z == 13);
    assert(actor.lighting.position.x == 7 && actor.lighting.position.y == 12 && actor.lighting.position.z == 3);
}
