#include "cut_quad.h"
#include "magic_spark.h"
#include "screen.h"

extern int effectViewIndex;

MagicCircle *createMagicCircle(const Vec4 *center)
{
    MagicCircle *current = (MagicCircle *)createTask(updateMagicCircle, 23000, sizeof(MagicCircle), "Magic");
    int i;
    if (current) {
        current->alternate = drawMagicCircle;
        current->group = 17;
        copyVector(&current->center, center);
        for (i = 0; i < 4; ++i) {
            current->angle[0][i] = wrapAngle(i * 3.1415927f / 2);
            current->angle[1][i] = wrapAngle(i * 3.1415927f / 2);
        }
        current->life = 50;
        current->visible = 0;
    }
    return current;
}

void updateMagicCircle(void *data)
{
    MagicCircle *current = (MagicCircle *)data;
    int i, j;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    for (j = 0; j < 4; ++j) {
        current->angle[0][j] = wrapAngle(current->angle[0][j] + 0.02f);
        current->angle[1][j] = wrapAngle(current->angle[1][j] + 0.04f);
    }
    for (i = 0; i < 2; ++i) {
        for (j = 0; j < 4; ++j) {
            copyVector(&current->corners[i][j], &current->center);
            current->corners[i][j].x += sine(current->angle[i][j]) * 200;
            current->corners[i][j].z += cosine(current->angle[i][j]) * 200;
            current->corners[i][j].y -= 4;
        }
    }
    current->alpha = (unsigned char)(current->life * 2);
    if (current->life)
        --current->life;
    if (!current->visible)
        current->visible = 1;
    drawMagicCircle(data);
}

void drawMagicCircle(void *data)
{
    MagicCircle *current = (MagicCircle *)data;
    int count = 1, i;
    if (!current->visible)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderMagicCircle(current);
    }
}

void renderMagicCircle(MagicCircle *effect)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    for (int i = 0; i < 2; ++i) {
        int j;
        TexturedPoint face[4];
        int clipped[4];
        for (j = 0; j < 4; ++j) {
            face[j].x = effect->corners[i][j].x;
            face[j].y = -effect->corners[i][j].y + 5;
            face[j].z = effect->corners[i][j].z;
            test.x = FLOAT_COMPONENT(face[j].x);
            test.y = FLOAT_COMPONENT(face[j].y);
            test.z = FLOAT_COMPONENT(face[j].z);
            test.w = 1;
            apiTransform4(&test, &test, &world);
            apiTransform4(&test, &test, &camera);
            clipped[j] = rejectEffect(effectViewIndex, test);
        }
        if (clipped[0] && clipped[1] && clipped[2] && clipped[3])
            continue;
        face[0].u = 0.75f;
        face[0].v = 0.5f;
        face[1].u = 1;
        face[1].v = 0.5f;
        face[2].u = 0.75f;
        face[2].v = 0.75f;
        face[3].u = 1;
        face[3].v = 0.75f;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(effect->alpha) << 24) | 0x410a0a;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(test.z);
        appendEffectWord(8);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_WORLD_VERTEX(face[0]);
        APPEND_WORLD_VERTEX(face[1]);
        APPEND_WORLD_VERTEX(face[3]);
        APPEND_WORLD_VERTEX(face[2]);
        endEffect();
    }
}

SparkSmoke *createSparkSmoke(const Vec4 *center)
{
    SparkSmoke *current = (SparkSmoke *)createTask(updateSparkSmoke, 23000, sizeof(SparkSmoke), "TspkS");
    int i;
    if (current) {
        current->alternate = drawSparkSmoke;
        current->group = 17;
        copyVector(&current->center, center);
        current->spreadTime = 50;
        current->life = current->spreadTime + 10;
        for (i = 0; i < 30; ++i)
            current->phase[i] = 0;
    }
    return current;
}

void updateSparkSmoke(void *data)
{
    SparkSmoke *current = (SparkSmoke *)data;
    int i;
    float angle;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 30; ++i) {
        switch (current->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 30;
            delta.y = (randomUnit() + -0.5f) * 20;
            delta.z = (randomUnit() + -0.5f) * 30;
            delta.w = 0;
            addVector(&current->position[i], &current->center, &delta);
            angle = wrapAngle(i / 30.0f * 6.2831855f);
            current->velocity[i].x = sine(angle) * 15;
            current->velocity[i].y = 0;
            current->velocity[i].z = cosine(angle) * 15;
            current->velocity[i].w = 0;
            if (current->spreadTime < 40)
                scaleXYZ(&current->velocity[i], &current->velocity[i], 0.4f);
            current->size[i] = randomUnit() * 50 + 100;
            current->tile[i] = (short)randomBelow(4);
            current->alpha[i] = 0;
            current->timer[i] = (short)randomBelow(40);
            ++current->phase[i];
            break;
        case 1:
            if (current->spreadTime > 10)
                scaleXYZ(&current->velocity[i], &current->velocity[i], 0.9f);
            else
                scaleXYZ(&current->velocity[i], &current->velocity[i], 0.98f);
            current->velocity[i].y -= 0.15f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->size[i] -= 0.5f;
            current->alpha[i] = (unsigned char)current->timer[i];
            if (current->timer[i])
                --current->timer[i];
            else if (current->life > 40)
                current->phase[i] = 0;
        }
    }
    drawSparkSmoke(data);
    if (current->spreadTime)
        --current->spreadTime;
    if (current->life)
        --current->life;
}

void drawSparkSmoke(void *data)
{
    SparkSmoke *current = (SparkSmoke *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderSparkSmoke(current, i);
}

void renderSparkSmoke(SparkSmoke *cloud, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint v[4];
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (int i = 0; i < 30; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->timer[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(cloud->position[i].x);
        world.rows[3].y = -cloud->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(cloud->position[i].z);
        v[0].x = -cloud->size[i];
        v[0].y = -cloud->size[i];
        v[1].x = FLOAT_COMPONENT(cloud->size[i]);
        v[1].y = -cloud->size[i];
        v[2].x = -cloud->size[i];
        v[2].y = FLOAT_COMPONENT(cloud->size[i]);
        v[3].x = FLOAT_COMPONENT(cloud->size[i]);
        v[3].y = FLOAT_COMPONENT(cloud->size[i]);
        v[0].u = v[2].u = (cloud->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(cloud->alpha[i]) << 24) | 0x828278;
        test = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(screen, world, camera, test, v, subtractTextureQuad, 6, continue);
    }
}
