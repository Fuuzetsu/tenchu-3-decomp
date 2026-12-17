#include "hook_hit.h"

static int wireEffects;
Task *createWireEffect(Vec4 *point, Vec4 *normal, ModelLighting *model)
{
    if (model == &first.lighting) {
        assert(point == &first.stagePosition && normal == &first.contactNormal);
        ++throwWires;
        return nullptr;
    }
    assert(model == &player.lighting && normal == &player.contactNormal);
    assert(point->x == 3 && point->y == 7 && std::fabs(point->z) == player.radius);
    assert(!normal->w && dotXYZ(normal, normal) == 1);
    ++wireEffects;
    return nullptr;
}

static void hookAndWallImpact()
{
    for (bool pal : {false, true}) {
        for (bool front : {false, true}) {
            resetHit();
            if (pal)
                gameFlags |= Timing50Hz;
            WorldItem hook = {};
            hook.category = 10002;
            hook.owner = &player;
            hook.damageFlags = 0x800000;
            first.position = first.stagePosition = {0, -82, -276, 1};
            first.stateFlags = front ? 0 : 0x200;
            first.combatFlags = front ? 0x40000000 : 0;
            first.impact.source = &hook;
            actions[79] = hookedActorAction;
            setActorAction(&first, 79);
            shakes = 0;
            first.updateAction(&first);
            assert(shakes == 1 && hitVoice == 8 && hitChannels == 2);
            assert(std::fabs(first.dropSpeed - 82 / (pal ? 41.0f : 49.2f)) < 0.0001f);
            assert(std::fabs(first.speedDecay - 5) < 0.0001f);
            if (front) {
                assert(first.animation == 70);
                first.flags |= AnimationEnded;
                first.updateAction(&first);
            }
            assert(first.phase == 2 && first.animation == (front ? 30 : 36));
            first.updateAction(&first);
            assert(first.postAction == moveHookedActor);
            first.postAction(&first);
            assert(std::fabs(first.movement.z - 5) < 0.0001f);
            assert(std::fabs(first.movement.y - first.dropSpeed + 0.26f * (pal ? 46.8f : 47.2f)) < 0.0001f);
            first.flags |= ActorLanded;
            first.landingPosition = {1, 2, 3, 1};
            first.updateAction(&first);
            assert(first.impact.landingPhase == 3 && first.animation == (front ? 31 : 37));
            first.flags |= AnimationEnded;
            first.updateAction(&first);
            assert(first.phaseFrame == 1 && first.enemyDelay == (pal ? 15 : 19));
        }
    }

    animations[209] = {9, 4, 0};
    animations[212] = {10, 4, 0};
    for (bool front : {false, true}) {
        for (bool wall : {false, true}) {
            resetHit();
            actions[81] = wallImpactAction;
            first.position.z = front ? -40 : 40;
            flashCount = wireEffects = shakes = 0;
            applyHitReaction(&player, &first, 0x10);
            player.updateAction(&player);
            assert(player.phase == 1 && player.animation == (front ? 208 : 211));
            assert(flashCount == 1 && hitChannels == 4);
            player.flags |= MovementBlocked;
            player.contactNormal = {1, 0, front ? -1.0f : 1.0f, 1};
            player.updateAction(&player);
            assert(!wireEffects && !shakes && player.phase == 1 && player.movement.y == -0.01f);
            if (wall) {
                player.contactNormal = {0, 0, front ? -2.0f : 2.0f, 1};
                player.updateAction(&player);
                assert(player.phase == 10 && player.animation == (front ? 209 : 212));
                assert(shakes == 1 && lastSound == 68 && wireEffects == 1);
                player.lighting.frame = 7;
                player.updateAction(&player);
                assert(player.phase == 11 && (player.flags & AnchorsSet));
                player.flags |= AnimationEnded;
                player.updateAction(&player);
                assert(player.phase == 12 && player.dropSpeed == (front ? 8.2f : 8.0f));
                player.updateAction(&player);
                assert(player.phase == 13 && player.movement.y > 8);
                player.flags |= ActorLanded;
                player.landingPosition.y = 22;
                player.updateAction(&player);
                assert(player.phase == 14 && player.animation == (front ? 210 : 213));
                assert(player.stagePosition.y == 22);
                player.flags |= AnimationEnded;
                player.updateAction(&player);
                assert(player.phase == 3 && lastEvent == FrameMaterialEffect);
                player.updateAction(&player);
                assert(player.phase == 4 && player.animation == (front ? 43 : 41));
            } else {
                player.flags &= ~MovementBlocked;
                for (int i = 0; i < 70 && player.movement.y < 0; ++i)
                    player.updateAction(&player);
                assert(player.movement.y > 0 && (player.flags & 0x40000));
                player.flags |= ActorLanded;
                scriptDraws({{320, 11}});
                player.updateAction(&player);
                assert(player.phase == 2 && player.animation == 214 && drawIndex == drawCount);
                player.flags |= AnimationEnded;
                player.updateAction(&player);
                assert(player.phase == 2 && (player.stateFlags & 0x200));
                player.flags |= ActorLanded;
                player.updateAction(&player);
                assert(player.phase == 4 && player.animation == 43 && lastEvent == FrameMaterialEffect);
            }
            player.updateAction(&player);
            assert(player.phase == 5 && player.enemyDelay == 29);
        }
    }
}
