#include "effect_render.h"
#include "effect_vertices.h"
#include "projection.h"
#include "view.h"
#include "water.h"

PacketCursor *updateWaterDrops(PacketCursor *cursor, Water *water)
{
    int n, active;
    WaterDrop *drop;
    setProjection(&primaryView.viewProjection);
    active = 0;
    for (n = 0; n < 10; ++n) {
        drop = &water->drops[n];
        if (drop->active) {
            cursor = advanceWaterDrop(cursor, drop, water);
            ++active;
        }
    }
    return cursor;
}

PacketCursor *redrawWaterDrops(PacketCursor *cursor, Water *water)
{
    int n, active;
    WaterDrop *drop;
    cursor = passPacket(cursor);
    setProjection(&primaryView.viewProjection);
    active = 0;
    for (n = 0; n < 10; ++n) {
        drop = &water->drops[n];
        if (drop->active) {
            cursor = drawWaterDrop(cursor, drop);
            ++active;
        }
    }
    return cursor;
}

PacketCursor *advanceWaterDrop(PacketCursor *cursor, WaterDrop *drop, Water *water)
{
    drop->tail.x = drop->position.x - drop->dx * 10.0f;
    drop->tail.y = drop->position.y - 320.0f;
    drop->tail.z = drop->position.z - drop->dz * 10.0f;
    drop->position.x += drop->dx;
    drop->position.y += 32.0f;
    drop->position.z += drop->dz;
    if (drop->position.y >= 0.0f) {
        addRipple(water, drop->splash.column, drop->splash.row, drop->splash.amplitude,
                  drop->splash.period, drop->splash.length, drop->splash.speed, drop->splash.decay);
        if (drop->once)
            drop->active = 0;
        else
            resetWaterDrop(drop);
        return cursor;
    }
    cursor = drawWaterDrop(cursor, drop);
    return cursor;
}

PacketCursor *drawWaterDrop(PacketCursor *cursor, WaterDrop *drop)
{
    unsigned alpha = 55;
    ApiMatrix world;
    {
        Vec4 position;
        TexturedPoint quad[4];
        apiIdentity(&world);
        copyVector(&position, &drop->position);
        quad[0].z = quad[1].z = quad[2].z = quad[3].z = 0.0f;
        quad[0].u = quad[2].u = 169.0f / 512.0f;
        quad[1].u = quad[3].u = 217.0f / 512.0f;
        quad[0].v = quad[1].v = 41.0f / 512.0f;
        quad[2].v = quad[3].v = 89.0f / 512.0f;

        for (int n = 0; n < 20; ++n) {
            float halfX, yRadius;
            world.rows[3].x = position.x;
            world.rows[3].y = 0.0f - position.y;
            world.rows[3].z = position.z;
            halfX = (80 - n) / 16.0f;
            yRadius = (40 - n) / 8.0f;
            quad[0].x = quad[2].x = 0.0f - halfX;
            quad[1].x = quad[3].x = halfX;
            quad[0].y = quad[1].y = 0.0f - yRadius;
            quad[2].y = quad[3].y = yRadius;
            quad[0].color = quad[1].color = quad[2].color = quad[3].color =
                (alpha << 24) | 0xffffff;
            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
            appendEffectFloat(0.0f);
            appendEffectWord(47);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_QUAD(quad, APPEND_WORLD_VERTEX);
            endEffect();
            position.w = 2.0f / 9.0f;
            position.x -= drop->dx * position.w;
            position.y -= 32.0f * position.w;
            position.z -= drop->dz * position.w;
            // The attempted clamp is unreachable with unsigned alpha.
            if ((alpha -= 2) < 0)
                alpha = 0;
        }
    }
    return cursor;
}

void resetWaterDrop(WaterDrop *drop)
{
    int fromX = randomBelow(57) + 4;
    int row = randomBelow(56) + 4;
    float ticks;
    drop->splash.column = fromX + randomBelow(8) - 4;
    drop->splash.row = row + randomBelow(8) - 4;
    drop->position.x = (fromX - 32.0f) * 4.0f;
    drop->position.z = (32.0f - row) * 4.0f;
    drop->position.y = -200.0f - randomUnit() * 32.0f;
    ticks = drop->position.y / 32.0f;
    drop->dx = ((drop->splash.column - 32.0f) * 4.0f - drop->position.x) / ticks;
    drop->dz = ((32.0f - drop->splash.row) * 4.0f - drop->position.z) / ticks;
    drop->splash.amplitude = 0.0f;
}

WaterDrop *addWaterDrop(Water *water, const Vec4 *start, const Vec4 *end,
                        const RippleParameters *splash)
{
    int n;
    float frames;
    WaterDrop *slot;
    for (n = 0; n < 10; ++n) {
        slot = &water->drops[n];
        if (!slot->active) {
            copyVector(&slot->tail, start);
            copyVector(&slot->position, start);
            subtractVector(&slot->delta, end, start);
            frames = slot->delta.y / 32.0f;
            slot->dx = slot->delta.x / frames;
            slot->dz = slot->delta.z / frames;
            slot->splash.column = splash->column;
            slot->splash.row = splash->row;
            slot->splash.amplitude = splash->amplitude;
            slot->splash.period = splash->period;
            slot->splash.length = splash->length;
            slot->splash.speed = splash->speed;
            slot->splash.decay = splash->decay;
            slot->active = 1;
            slot->once = 1;
            return slot;
        }
    }
    return 0;
}
