#include "cut_actions.h"
#include "draw_queue.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "packet_api.h"

struct CutFlash : Task {
    Vec4 position;
    int size;
    unsigned char alpha;
    short duration, life, phase;
};

void updateCutFlash(void *task);
void drawCutFlash(void *task);
void drawFlashSprite(CutFlash *flash);
void drawFlashScreen(CutFlash *flash);

Task *createCutFlash(const Vec4 *position, int duration)
{
    CutFlash *flash = (CutFlash *)createTask(updateCutFlash, 24000, sizeof(CutFlash), "flash");
    if (flash) {
        flash->alternate = drawCutFlash;
        copyVector(&flash->position, position);
        flash->duration = (short)(duration + 25);
        flash->life = flash->duration;
        flash->phase = 0;
    }
    return flash;
}

void updateCutFlash(void *task)
{
    CutFlash *flash = (CutFlash *)task;
    if ((stageSignals & EndStage) || !flash->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (flash->phase) {
    case 0:
        flash->group = 17;
        flash->size = 0;
        flash->alpha = 0;
        ++flash->phase;
        break;
    case 1:
        if (flash->life >= flash->duration - 15)
            flash->size += 640;
        if (flash->life > flash->duration - 15)
            flash->alpha = (unsigned char)((flash->duration - flash->life) * 8);
        else if (flash->life > 10)
            flash->alpha = 240;
        else
            flash->alpha = (unsigned char)(flash->life * 24);
    }
    drawCutFlash(task);
    if (flash->life)
        --flash->life;
}

void drawCutFlash(void *task)
{
    CutFlash *flash = (CutFlash *)task;
    if (!flash->phase)
        return;
    if (flash->life > 10)
        drawFlashSprite(flash);
    drawFlashScreen(flash);
}

void drawFlashSprite(CutFlash *flash)
{
    ApiMatrix view, world;
    float size = flash->size / 16.0f;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].x = FLOAT_COMPONENT(flash->position.x);
    world.rows[3].y = -flash->position.y;
    world.rows[3].z = FLOAT_COMPONENT(flash->position.z);
    world.rows[3].w = 1;
    v[0].x = -size;
    v[1].x = FLOAT_COMPONENT(size);
    v[2].x = -size;
    v[3].x = FLOAT_COMPONENT(size);
    v[0].y = -size;
    v[1].y = -size;
    v[2].y = FLOAT_COMPONENT(size);
    v[3].y = FLOAT_COMPONENT(size);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 224.5f / 256;
    v[1].u = v[3].u = 255.5f / 256;
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = 0xf0ffffff;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    appendEffectFloat(0);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);
    endEffect();
}

void drawFlashScreen(CutFlash *flash)
{
    ScreenPoint v[4];
    v[0].x = 0;
    v[0].y = 0;
    v[1].x = 640;
    v[1].y = 0;
    v[2].x = 0;
    v[2].y = 480;
    v[3].x = 640;
    v[3].y = 480;
    v[0].z = v[1].z = v[2].z = v[3].z = 0xffffff / 150994944.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(flash->alpha) << 24) | 0xffffff;
    setPacketBlend(0, PacketAdditive);
    drawQueue.screenQuad(v);
}
