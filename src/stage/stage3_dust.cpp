#include "block_pool.h"
#include "cut_quad.h"
#include "linkage.h"
#include "stage3_dust.h"

DATA_SECTION Vec4 stage3DustSites[2] = {
    {5020, -645, -6369, 0},
    {4670, -1025, -6815, 0}
};

void createStage3Dust()
{
    Stage3Dust *current = (Stage3Dust *)createTask(updateStage3Dust, 23000, sizeof(Stage3Dust), "Dust03");
    unsigned group;
    int j;
    current->alternate = drawStage3Dust;
    current->group = 17;
    resourcePool.allocate((void **)&current->groups, 2 * sizeof(Stage3DustGroup));
    for (group = 0; group < 2; ++group) {
        for (j = 0; j < 4; ++j)
            current->groups[group].life[j] = 0;
        current->groups[group].puffTimer = 0;
        for (j = 0; j < 4; ++j)
            current->groups[group].pointLife[j] = 0;
        current->groups[group].pointTimer = 0;
    }
}

void updateStage3Dust(void *data)
{
    Stage3Dust *current = (Stage3Dust *)data;
    unsigned group;
    int j;
    for (group = 0; group < 2; ++group) {
        if (areaIsActive(&stage3DustSites[group], 0)) {
            ++current->groups[group].puffTimer;
            if (current->groups[group].puffTimer > 60) {
                current->groups[group].puffTimer = 0;
                for (j = 0; j < 4; ++j) {
                    if (!current->groups[group].life[j]) {
                        current->groups[group].life[j] = 180;
                        copyVector(&current->groups[group].position[j], &stage3DustSites[group]);
                        current->groups[group].velocity[j].x = 0;
                        current->groups[group].velocity[j].y = randomBelow(8) * 0.1f + 0.5f;
                        current->groups[group].velocity[j].z = 0;
                        current->groups[group].velocity[j].w = 1;
                        current->groups[group].tile[j] = (unsigned char)randomBelow(4);
                        break;
                    }
                }
            }
            for (j = 0; j < 4; ++j) {
                if (current->groups[group].life[j]) {
                    --current->groups[group].life[j];
                    addVector(&current->groups[group].position[j], &current->groups[group].position[j],
                              &current->groups[group].velocity[j]);
                }
            }
            ++current->groups[group].pointTimer;
            if (current->groups[group].pointTimer > 10) {
                current->groups[group].pointTimer = 0;
                for (j = 0; j < 4; ++j) {
                    if (!current->groups[group].pointLife[j]) {
                        current->groups[group].pointLife[j] = 60;
                        copyVector(&current->groups[group].point[j], &stage3DustSites[group]);
                        current->groups[group].point[j].x += randomBelow(100) * 1.0f + -50;
                        current->groups[group].point[j].z += randomBelow(100) * 1.0f + -50;
                        current->groups[group].step[j].x = 0;
                        current->groups[group].step[j].y = randomBelow(30) * 0.1f + 2;
                        current->groups[group].step[j].z = 0;
                        current->groups[group].step[j].w = 1;
                        break;
                    }
                }
            }
            for (j = 0; j < 4; ++j) {
                if (current->groups[group].pointLife[j]) {
                    --current->groups[group].pointLife[j];
                    addVector(&current->groups[group].point[j], &current->groups[group].point[j],
                              &current->groups[group].step[j]);
                }
            }
        }
    }
    drawStage3Dust(data);
}

void drawStage3Dust(void *data)
{
    Stage3Dust *current = (Stage3Dust *)data;
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    unsigned group;
    int j;
    effectView(0, &viewMatrix);
    if (stageSignals & EndStage) {
        resourcePool.release((void **)&current->groups);
        destroyTask(current);
        return;
    }
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = 224.5f / 256;
    face[2].v = face[3].v = 255.5f / 256;
    for (group = 0; group < 2; ++group) {
        if (areaIsActive(&stage3DustSites[group], 0)) {
            apiInverse(&world, 0, &viewMatrix);
            world.rows[3].w = 1;
            for (j = 0; j < 4; ++j) {
                if (current->groups[group].life[j]) {
                    world.rows[3].x = current->groups[group].position[j].x;
                    world.rows[3].y = -current->groups[group].position[j].y;
                    world.rows[3].z = current->groups[group].position[j].z;
                    // The tile is read twice. Its local is then reused for the fade.
                    int alpha = current->groups[group].tile[j];
                    face[0].u = face[2].u = (current->groups[group].tile[j] * 32 + 0.5f) / 256;
                    face[1].u = face[3].u = face[0].u + 31.0f / 256;
                    float radius = (180 - current->groups[group].life[j]) * 0.5f + 50;
                    face[0].x = -radius;
                    face[0].y = -radius;
                    face[1].x = FLOAT_COMPONENT(radius);
                    face[1].y = -radius;
                    face[2].x = -radius;
                    face[2].y = FLOAT_COMPONENT(radius);
                    face[3].x = FLOAT_COMPONENT(radius);
                    face[3].y = FLOAT_COMPONENT(radius);
                    alpha = 90;
                    if (current->groups[group].life[j] > alpha) {
                        int scale = alpha / 90;
                        alpha = 90 - (current->groups[group].life[j] - alpha);
                        face[0].color = ((alpha * scale) << 24) | 0x050505;
                    } else {
                        face[0].color = (current->groups[group].life[j] << 24) | 0x050505;
                    }
                    face[1].color = face[2].color = face[3].color = face[0].color;
                    test = ApiVector4(0, 0, 0, 1);
                    SUBMIT_CUT_QUAD(world, viewMatrix, test, face, BlendOne, 6);
                }
            }
            // The point list reuses the last depth (undefined before the first puff)
            // and declares a textured format even though it only writes position and color.
            apiIdentity(&world);
            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS((drawSolidList<PointList, InverseSourceAlpha>)));
            appendEffectFloat(test.z);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            int count;
            for (j = 0, count = 0; j < 4; ++j) {
                if (current->groups[group].pointLife[j]) {
                    ScreenPoint vertex;
                    vertex.x = current->groups[group].point[j].x;
                    vertex.y = -current->groups[group].point[j].y;
                    vertex.z = current->groups[group].point[j].z;
                    test.x = FLOAT_COMPONENT(vertex.x);
                    test.y = FLOAT_COMPONENT(vertex.y);
                    test.z = FLOAT_COMPONENT(vertex.z);
                    apiTransform4(&test, &test, &world);
                    apiTransform4(&test, &test, &viewMatrix);
                    if (rejectEffect(0, test))
                        continue;
                    if (60 - current->groups[group].pointLife[j] < 20)
                        vertex.color = ((60 - current->groups[group].pointLife[j]) << 24) | 0x808020;
                    else
                        vertex.color = 0x3c808020;
                    APPEND_SOLID_VERTEX(vertex);
                    ++count;
                }
            }
            appendEffectWord(count);
            endEffect();
        }
    }
}
