    struct {
        float radius;
        int hit;
#ifdef FLASH_BOMB
        CollisionBody *source;
        Actor *enemy;
        int i;
        float distance;
#endif
        int divisor;
        WorldItem *body;
    } s;
    s.body = ITEM;
    switch (ITEM->phase) {
    case 0:
        if (!s.body->timer++)
            s.body->bounceSpeed = gameFlags & Timing50Hz ? -2.4f : -2.0f;
        if (s.body->timer < 4) {
            ITEM->speed = 2.0f;
            ITEM->displacement.y = s.body->bounceSpeed;
            s.body->bounceSpeed *= 0.6f;
            ITEM->displacement.w = 0.0f;
            ITEM->phase = 1;
        } else {
#ifdef FLASH_BOMB
            if (fadeComplete())
                startFade(gameFlags & Timing50Hz ? 50 : 60, FromWhite);
            s.source = s.body;
            for (s.i = 0; s.i < stageActors.count; ++s.i) {
                s.enemy = stageActors.actors[s.i];
                if (s.enemy) {
                    if (s.enemy->update == waitForMission)
                        continue;
                    if (s.enemy->health > 0.0f && updateEnemyArea(s.enemy) &&
                        !(s.enemy->stateFlags & 0x80000)) {
                        s.distance = distanceSquared(&s.source->position, &s.enemy->position);
                        // At close range the flash also catches actors looking away.
                        if (s.enemy->type->sightRange * s.enemy->type->sightRange > s.distance &&
                            300.0f > absoluteValue(s.source->position.y - s.enemy->position.y) &&
                            canSeePoint(s.enemy, &s.source->position) &&
                            (facingObject(s.enemy, s.source, 1.3962635f) || 90000.0f > s.distance)) {
                            applyHitReaction(s.enemy, s.source, 0x8f0020);
                            if (!(s.enemy->alertState & 8)) {
                                s.enemy->alertState = 2;
                                s.enemy->behaviorTimer = 0;
                                s.enemy->behaviorPhase = 0;
                            }
                            if (enemyExitActions[s.enemy->type->character])
                                enemyExitActions[s.enemy->type->character](s.enemy);
                        }
                    }
                }
            }
            ITEM->phase = 3;
#else
            ITEM->phase = 2;
#endif
            ITEM->speed = 0.0f;
            drawItemModel(ITEM);
            return;
        }
        break;
    case 2:
        drawItemModel(ITEM);
        return;
    case 3:
#ifndef FLASH_BOMB
        unregisterWorldItem(ITEM);
#endif
        ITEM->postAction = emptyTask;
        s.body->actionTime = 0;
        ++ITEM->phase;
    case 4:
        if (s.body->actionTime++ > (gameFlags & Timing50Hz ? 66 : 80))
            retireWorldItem(ITEM);
        else {
            s.divisor = s.body->actionTime / 10 + 1;
            if (!(s.body->actionTime % s.divisor))
                drawItemModel(ITEM);
        }
        return;
    }
    STEP_ITEM_XZ(ITEM, s.body);
#define SAVED_RADIUS s.radius
#include "item_bomb_step.inl"
#undef SAVED_RADIUS
