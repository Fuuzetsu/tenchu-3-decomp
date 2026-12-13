#include "attachment.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"

void updateAttachmentBlood(EquipmentAttachment *item)
{
    AttachmentBlood *current = &item->blood;
    int i;
    if ((stageSignals & 1) || !(item->parentModel->renderFlags & 0x2000000)) {
        item->parentModel->renderFlags &= ~0x4000000;
        for (i = 0; i < 20; ++i)
            current->phase[i] = 0;
        return;
    }
    for (i = 0; i < 20; ++i) {
        switch (current->phase[i]) {
        case 0: {
            Vec4 delta;
            subtractVector(&delta, &item->trail[item->trailIndex & 7][1], &item->trail[item->trailIndex & 7][0]);
            scaleXYZ(&delta, &delta, randomUnit() * 0.3f + 0.7f);
            addVector(&current->position[i], &item->trail[item->trailIndex & 7][0], &delta);
            subtractVector(&current->velocity[i], &item->trail[item->trailIndex & 7][1],
                           &item->trail[item->trailIndex & 7][0]);
            normalizedVector(&current->velocity[i], &current->velocity[i]);
            scaleXYZ(&current->velocity[i], &current->velocity[i], 4);
            current->velocity[i].w = 0;
            current->tile[i] = randomBelow(4);
            current->size[i] = randomUnit() * 8 + 4;
            current->alpha[i] = 0;
            if (!i)
                current->timer[i] = 15;
            else
                current->timer[i] = randomBelow(current->timer[0]);
            ++current->phase[i];
            break;
        }
        case 1:
            current->velocity[i].y += 0.5f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (current->timer[i] % 4 == 0 && current->tile[i] < 3)
                ++current->tile[i];
            current->size[i] += 3;
            current->alpha[i] = current->timer[i] * 10;
            if (current->timer[i])
                --current->timer[i];
            else
                current->phase[i] = 0;
        }
    }
    drawAttachmentBlood(item);
    // The first drop supplies the lifetime for the entire batch.
    if (!current->timer[0]) {
        item->parentModel->renderFlags &= ~0x4000000;
        item->parentModel->renderFlags &= ~0x2000000;
        for (i = 0; i < 20; ++i)
            current->phase[i] = 0;
    }
}

void drawAttachmentBlood(EquipmentAttachment *item)
{
    AttachmentBlood *current = &item->blood;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (item->parentModel->renderFlags & 0x2000000)
            drawAttachmentDrops(current, i);
    }
}

void drawAttachmentDrops(AttachmentBlood *drops, int screen)
{
    ApiMatrix camera, matrix;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(screen, &camera);
    apiInverse(&matrix, 0, &camera);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (i = 0; i < 20; ++i) {
        if (!drops->phase[i])
            continue;
        if (!drops->timer[i] || drops->timer[i] >= 40)
            continue;
        point = ApiVector4(0, 0, 0, 1);
        matrix.rows[3].x = FLOAT_COMPONENT(drops->position[i].x);
        matrix.rows[3].y = -drops->position[i].y;
        matrix.rows[3].z = FLOAT_COMPONENT(drops->position[i].z);
        v[0].x = FLOAT_COMPONENT(drops->size[i]);
        v[1].x = 0;
        v[2].x = 0;
        v[3].x = -drops->size[i];
        v[0].y = 0;
        v[1].y = FLOAT_COMPONENT(drops->size[i]);
        v[2].y = -drops->size[i];
        v[3].y = 0;
        v[0].u = v[2].u = (drops->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(drops->alpha[i]) << 24) | 0x400000;
        apiTransform4(&point, &point, &matrix);
        apiTransform4(&point, &point, &camera);
        if (rejectEffect(screen, point))
            continue;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        appendEffectFloat(point.z);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&matrix);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
