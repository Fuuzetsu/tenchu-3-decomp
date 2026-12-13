// Moths and fireflies move about the placement even when close to the
// player. A disturbance expands the orbit briefly, then lets it contract.
{
    FlyingSprite *sprite = (FlyingSprite *)task;
    Vec4 delta;
    if ((stageSignals & EndStage) || sprite->stop) {
        destroyTask((Task *)task);
        return;
    }
    if (positionIsActive(sprite->target)
#ifndef FIREFLY
        && distanceXYZ(sprite->target, &primaryCamera->eye) < 2000
#endif
    ) {
        switch (sprite->phase) {
        case 0:
            copyVector(&sprite->center, sprite->target);
            sprite->angle = 0;
            sprite->turn = 0;
            sprite->rise = 0;
#ifdef FIREFLY
            sprite->radius = 20;
#else
            sprite->radius = 70;
#endif
            sprite->extraRadius = 0;
            sprite->position.x = cosine(sprite->angle) * sprite->radius;
            sprite->position.z = sine(sprite->angle) * sprite->radius;
            sprite->position.y = sprite->target->y;
            sprite->position.w = 1;
            sprite->scatter = 0;
            sprite->frame = 0;
            ++sprite->phase;
            break;
        case 1:
            subtractVector(&delta, sprite->target, &sprite->center);
            normalizedVector(&delta, &delta);
            scaleXYZ(&delta, &delta, 5);
            addVector(&sprite->center, &sprite->center, &delta);
            sprite->radius += randomUnit() + -0.5f;
            if (sprite->radius > 90)
                sprite->radius = 90;
            if (sprite->radius < 40)
                sprite->radius = 40;
            if (!sprite->scatter) {
                copyVector(&delta, &playerActors[0]->stagePosition);
                delta.y -= 100;
                if (distanceXYZ(&delta, sprite->target) < 120 && (actorState(playerActors[0]) & 0x100))
                    sprite->scatter = 110;
            } else {
                if (sprite->scatter > 100)
                    sprite->extraRadius += randomUnit() * 5 + 10;
                else
                    sprite->extraRadius -= randomUnit() + 1;
                if (sprite->extraRadius < 0)
                    sprite->extraRadius = 0;
                --sprite->scatter;
            }
            sprite->turn += (randomUnit() + -0.5f) * 0.02f;
            if (sprite->turn > 0.1f)
                sprite->turn -= 0.01f;
            if (sprite->turn < -0.1f)
                sprite->turn += 0.01f;
            sprite->angle = wrapAngle(sprite->angle + sprite->turn);
            sprite->position.x = sprite->center.x + (sprite->radius + sprite->extraRadius) * cosine(sprite->angle);
            sprite->position.z = sprite->center.z + (sprite->radius + sprite->extraRadius) * sine(sprite->angle);
            sprite->rise += randomUnit() + -0.5f;
            if (sprite->position.y > sprite->target->y + 20)
                sprite->rise = -0.5f;
            else if (sprite->position.y < sprite->target->y - 40)
                sprite->rise = 0.5f;
            sprite->position.y += sprite->rise;
#ifdef FIREFLY
            if (++sprite->frame >= 11)
#else
            if (++sprite->frame >= 6)
#endif
                sprite->frame = 0;
#ifdef CHECK_ORBIT
            if (distanceXYZ(&sprite->position, &primaryCamera->eye) < 2000)
                DRAW(task);
#else
            DRAW(task);
#endif
        }
    }
}
#undef FIREFLY
#undef CHECK_ORBIT
#undef DRAW
