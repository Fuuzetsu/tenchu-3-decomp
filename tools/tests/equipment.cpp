// Included in the item fixture. The attachment task and timed effect
// have separate scheduler tests. Here we check which ones are selected.
static void checkEquipmentChanges()
{
    const int models[] = {1, 4, 5, 20, 6, 7, 3};
    const int firstFrames[] = {24, 24, 24, 6, 6, 6, 10};
    for (int id = 34; id <= 40; ++id) {
        for (int outgoing : {1, 17, 21}) {
            selectForUse(id);
            durationSeen = 0;
            actor.health = 50;
            actor.attachment->id = outgoing;
            assert(startItemAction(&actor, ItemCodeBase + id));
            assert(actor.attachment->id == models[id - 34]);
            bool returning = outgoing != 1 || id == 40;
            assert(actor.updateAction == (returning ? switchEquipmentSet : swapEquipmentModel));
            assert(durationSeen == (id == 39 ? 17 : 0));
            assert(actor.health == (id == 35 || id == 38 ? 30 : 50));
            assert(actor.events[0].frame == (returning ? (actor.type->character == Ayame ? 5 : 10)
                                                     : firstFrames[id - 34]));
            assert(actor.events[1].value == 29 && actor.events[2].type == FrameEnd);
            actor.updateAction(&actor);
            assert(actor.animation == (returning ? 158 : 113) && blendFrames == 8);
            assert(actor.phase == 1 && (actor.flags & AnchorsSet));
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(eventList == actor.events && actor.action == 3 && !(actor.flags & AnchorsSet));
        }
    }
    for (int id : {35, 38}) {
        selectForUse(id);
        actor.health = 7;
        assert(startItemAction(&actor, ItemCodeBase + id));
        assert(healthAfterChange[0] == 1 && healthBeforeChange[0] == 7 && actor.health == 1);
        drainEquipmentHealth(&actor);
        assert(actor.health == 1);
        for (int hz : {50, 60}) {
            gameFlags = hz == 50 ? Timing50Hz : 0;
            actor.health = 30;
            actor.effectFlags = playerStatus[0] = 0;
            for (int i = 0; i < hz; ++i)
                drainEquipmentHealth(&actor);
            assert(absoluteValue(actor.health - 29) < 0.0001f && playerStatus[0] == 16);
            assert(healthBeforeChange[0] == actor.previousHealth && healthAfterChange[0] == actor.health);
            actor.action = 90;
            actor.actionItemCode = 10003;
            actor.health = 2;
            drainEquipmentHealth(&actor);
            assert(actor.health == 2);
            actor.action = 3;
            actor.effectFlags = 2;
            playerStatus[0] = 0;
            drainEquipmentHealth(&actor);
            assert(actor.health < 2 && playerStatus[0] == 33);
        }
    }

    for (int id : {32, 47}) {
        ActorAnimation *motions[] = {rikimaruAlternateAnimations, ayameAlternateAnimations, tesshuAlternateAnimations};
        ActionBlend *blends[] = {rikimaruAlternateBlends, ayameAlternateBlends, tesshuAlternateBlends};
        for (int type = 0; type < 3; ++type) {
            selectForUse(id);
            actor.type->character = type;
            assert(startItemAction(&actor, ItemCodeBase + id));
            assert(actor.attachment->id == (id == 32 ? 17 : 21));
            assert(actor.animations == motions[type] && actor.actionBlends == blends[type]);
        }
    }

    for (int i = 0; i < EquipmentTypeCount; ++i) {
        if (!equipmentAnimations[i])
            continue;
        selectForUse(32);
        int type = FirstEquipmentType + i;
        bool reset = type == 86 || type == 99 || type == 101;
        actor.type->character = type;
        actor.type->attachmentId = 13;
        directionHistory = {};
        directionHistory.index = 18;
        assert(startItemAction(&actor, 10032));
        assert(actor.animations == alternateEquipmentAnimations[i] && actor.actionBlends == alternateEquipmentBlends[i]);
        assert(directionHistory.patterns == (reset ? alternateDirections : nullptr));
        assert(directionHistory.index == (reset ? 0 : 18));
        assert(startItemAction(&actor, 10034));
        assert(actor.animations == equipmentAnimations[i] && actor.actionBlends == equipmentBlends[i]);
        assert(directionHistory.patterns == (reset ? standardDirections : nullptr));
        assert(actor.attachment->id == 13);
    }
}

static void checkBow()
{
    const int models[] = {17, 13, 13, 4, 5, 20, 6, 7, 3, 13, 13, 13, 13, 13, 13, 21};
    for (int i = 0; i < 16; ++i) {
        selectForUse(33);
        actor.type->attachmentId = 13;
        assert(useActorItem(&actor) && actor.updateAction == useBow);
        assert(actor.attachment->id == 18 && actor.attachment->mode == 4);
        assert(actor.phase == 1 && actor.animation == 132);
        tick();
        assert(actor.attachment->id == 18);
        actor.updateAction(&actor);
        assert(actor.phase == 2 && arrow.joint == 7 && arrow.preset == 23);
        assert(actor.bag.slots[0].count == 1);
        if (i < 2) {
            viewState = 0;
            actor.lighting.rotation.y = 0;
            actor.position = {10, 5, 20, 1};
            if (i) {
                primaryCamera->target = {0, 0, 100, 1};
                for (int frame = 0; frame < 7; ++frame)
                    actor.updateAction(&actor);
                assert(actor.phase == 3 && actor.cameraMode == 40);
            }
            actor.buttons = 0;
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(actor.phase == 4);
            actor.updateAction(&actor);
            assert(actor.animation == 133 && actor.phase == 5 && lastSound == 3003);
            actor.lighting.frame = 29;
            actor.updateAction(&actor);
            assert(!arrow.flags && actor.phase == 5);
            actor.lighting.frame = 30;
            actor.updateAction(&actor);
            assert(actor.phase == 6 && (arrow.flags & 2));
            assert(arrow.target.z == (i ? 2000 : -1980));
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
        } else {
            actor.recentButtons = ButtonX;
            actor.updateAction(&actor);
            assert(!arrow.active && actor.bag.slots[0].count == 2);
        }
        assert(actor.action == 3);
        actor.bag.equipped = 10032 + i;
        tick();
        tick();
        assert(actor.attachment->id == models[i] && (actor.lighting.renderFlags & 0x40000000));
    }
    selectForUse(33);
    actor.stateFlags = 0x20000000;
    assert(!useActorItem(&actor));
    assert(startItemAction(&actor, 10033) && actor.updateAction == useLowBow);
    assert(actor.cameraMode == 41 && actor.attachment->id == 0);
    primaryCamera->target = {0, 0, 100, 1};
    actor.buttons = 0;
    for (int frame = 0; frame < 23; ++frame)
        actor.updateAction(&actor);
    assert(actor.phase == 4 && arrow.joint == 1 && arrow.target.z == 2099);
    for (int frame = 0; frame < 21; ++frame)
        actor.updateAction(&actor);
    assert(actor.action == 8 && actor.phase == 13);
}
