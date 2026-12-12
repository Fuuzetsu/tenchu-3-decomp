#include "environment.h"
#include "view.h"
#include "ayame_scene.h"

extern SpritePacket *spriteBuffer;

Water *createWater(Matrix4 *source, AyameScene *owner)
{
    Water *water = (Water *)createTask(startWater, 0x1800, sizeof(Water), "WATER");
    int i;
    WaterDrop *drop;
    if (water) {
        water->owner = owner;
        water->unknown4d254 = 0;
        water->source = source;
        water->rotation.x = 0.0f;
        water->rotation.y = 0.0f;
        water->rotation.z = 0.0f;
        water->rotation.w = 0.0f;
        water->position.x = 0.0f;
        water->position.y = 0.0f;
        water->position.z = 0.0f;
        water->position.w = 0.0f;
        water->phase = 0;
        water->intensity = 0;
        water->unknown2268 = 0;
        water->flags = 0;
        water->fade = 0.0f;
        water->wait = 0;
        for (i = 0; i < 24; ++i) {
            initRipple(&water->ripples[i]);
            water->ripples[i].active = 0;
        }
        for (i = 0; i < 10; ++i) {
            drop = &water->drops[i];
            drop->active = 0;
            drop->position.x = 0.0f;
            drop->position.y = 0.0f;
            drop->position.z = 0.0f;
            drop->position.w = 1.0f;
            drop->tail.x = 0.0f;
            drop->tail.y = 0.0f;
            drop->tail.z = 0.0f;
            drop->tail.w = 1.0f;
            drop->delta.x = 0.0f;
            drop->delta.y = 0.0f;
            drop->delta.z = 0.0f;
            drop->delta.w = 1.0f;
            drop->dx = 0.0f;
            drop->dz = 0.0f;
            drop->active = 0;
            drop->once = 0;
            drop->splash.amplitude = 0.0f;
        }
        initWaterGrid(water);
        water->unknown4d242 = 0;
        water->hold = 0;
        water->frame = 0;
        resetWaterDelay();
        *(unsigned *)&savedFogColor = 0;
    }
    return water;
}

void startWater(void *task)
{
    Water *water = (Water *)task;
    switch (water->phase) {
    case 0:
        water->flags |= 1;
        water->fade = 0.0f;
        ++water->phase;
    case 1:
        water->fade = 1.0f;
        water->wait = 1;
        ++water->phase;
    case 2:
        if (water->wait-- > 0)
            break;
        ++water->phase;
    case 3:
        water->fade = 0.0f;
        ++water->phase;
        break;
    case 4:
        water->update = updateWater;
        water->phase = 0;
        water->alternate = redrawWater;
    }
}

void updateWater(void *task)
{
    Water *work = (Water *)task;
    int n;
    Ripple *p;
    Matrix4 transform;
    work->flags &= ~2;
    work->clearHeights = 1;
    for (n = 0; n < 24; ++n) {
        p = &work->ripples[n];
        if (p->active)
            updateRipple(work, p, (float *)spriteBuffer);
    }
    updateWaterNormals(work);
    updateWaterUVs(work);
    identityMatrix(&transform);
    rotateXYZ(&transform, &transform, &work->rotation);
    translateMatrix(&transform, &transform, &work->position);
    multiplyMatrices(&transform, &primaryView.viewProjection, &transform);
    packetCursor = controlWater(work, packetCursor);
    packetCursor = updateWaterDrops(packetCursor, work);
    packetCursor = drawWaterGrid(packetCursor, &work->points[0][0], &work->texcoords[0][0]);
}

void redrawWater(void *task)
{
    Water *work = (Water *)task;
    Matrix4 transform;
    identityMatrix(&transform);
    rotateZYX(&transform, &transform, &work->rotation);
    translateMatrix(&transform, &transform, &work->position);
    combineMatrices(&transform, &primaryView.viewProjection, &transform);
    packetCursor = waterPacketState(work, packetCursor);
    packetCursor = redrawWaterDrops(packetCursor, work);
    packetCursor = drawWaterGrid(packetCursor, &work->points[0][0], &work->texcoords[0][0]);
}

PacketCursor *controlWater(Water *water, PacketCursor *cursor)
{
    AyameScene *command = water->owner;
    WaterDrop *drop;
    Vec4 origin, end;
    RippleParameters splash;
    switch (water->phase) {
    case 0:
        water->unknown4d254 = 0;
        water->phase = 2;
        break;
    case 90:
        if (water->intensity++ > 254) {
            ++water->phase;
            ++water->phase;
            --water->intensity;
        }
    case 1:
        if (water->intensity > 200) {
            water->hold = (short)(water->hold + 1);
            if (water->hold > 40)
                ++water->phase;
        }
        break;
    case 2:
        ++water->phase;
        water->intensity = 0;
        water->unknown2268 = 0;
    case 3:
        if (command->flags & RequestSplash) {
            command->flags &= ~RequestSplash;
            origin.x = 0.0f;
            origin.y = 0.0f;
            origin.z = 0.0f;
            origin.w = 1.0f;
            end.x = 0.0f;
            end.y = 0.0f;
            end.z = 0.0f;
            end.w = 0.0f;
            splash.column = command->splash.column;
            splash.row = command->splash.row;
            splash.length = command->splash.length;
            splash.amplitude = command->splash.amplitude;
            splash.period = command->splash.period;
            splash.speed = command->splash.speed;
            splash.decay = command->splash.decay;
            drop = addWaterDrop(water, &origin, &end, &splash);
            if (drop)
                drop->once = 1;
        }
    }
    ++water->frame;
    return cursor;
}

PacketCursor *waterPacketState(Water *water, PacketCursor *cursor)
{
    cursor = passPacket(cursor);
    cursor = passPacket(cursor, 1);
    switch (water->phase) {
    case 0:
    case 1:
        cursor = passPacket(cursor);
        cursor = passPacket(cursor);
        cursor = passPacketAlpha(cursor, water->intensity);
        cursor = passPacket(cursor, 1);
        break;
    case 2:
    case 3:
        cursor = passPacket(cursor);
        break;
    case 4:
        cursor = passPacket(cursor);
        break;
    case 5:
        cursor = passPacket(cursor);
        break;
    case 6:
        cursor = passPacket(cursor);
        break;
    case 7:
        cursor = passPacket(cursor);
    }
    cursor = passPacket(cursor);
    cursor = passPacket(cursor, 1);
    return cursor;
}

void closeWater(Water *water)
{
    destroyTask(water);
}
