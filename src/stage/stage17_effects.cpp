#include "block_pool.h"
#include "cut_quad.h"
#include "linkage.h"
#include "stage17_effects.h"

DATA_SECTION BlinkingLight stage17BlinkingLights[25] = {
    {{5200, -4810, -3100, 1}, 0},
    {{3800, -4810, -4300, 1}, 1},
    {{0, -4810, -4300, 1}, 0},
    {{8700, -4610, -3100, 1}, 0},
    {{8700, -4610, -2100, 1}, 1},
    {{9700, -4610, -3100, 1}, 1},
    {{9700, -4610, -2100, 1}, 0},
    {{8700, -4610, 100, 1}, 0},
    {{8700, -4610, 1100, 1}, 1},
    {{9700, -4610, 100, 1}, 1},
    {{9700, -4610, 1100, 1}, 0},
    {{4150, -2000, -7350, 1}, 0},
    {{2800, -2000, -7300, 1}, 1},
    {{4150, -2000, -6650, 1}, 0},
    {{2750, -2000, -6650, 1}, 1},
    {{2750, -2500, -8950, 1}, 0},
    {{3450, -2500, -8950, 1}, 1},
    {{4050, -2500, -8950, 1}, 0},
    {{4750, -2500, -8950, 1}, 1},
    {{8650, -2000, -7950, 1}, 0},
    {{8650, -2000, -6550, 1}, 1},
    {{8650, -2500, -6150, 1}, 0},
    {{8650, -2500, -5450, 1}, 1},
    {{8650, -2500, -4850, 1}, 0},
    {{8650, -2500, -4150, 1}, 1},
};

DATA_SECTION BeamSite stage17Beams[18] = {
    {{16850, 400, -4800, 1}, 0.52359879f, 1, 0},
    {{16700, 400, -5750, 1}, 0.52359879f, 6, 1},
    {{16550, 400, -6700, 1}, 0.52359879f, 2, 0},
    {{16000, 400, -7500, 1}, 0.52359879f, 0, 1},
    {{15450, 400, -8300, 1}, 0.52359879f, 3, 0},
    {{14600, 400, -8750, 1}, 0.52359879f, 4, 1},
    {{13750, 400, -9200, 1}, 0.52359879f, 7, 0},
    {{12850, 400, -9450, 1}, 0.52359879f, 1, 1},
    {{11950, 400, -9700, 1}, 0.52359879f, 5, 0},
    {{11050, 400, -9500, 1}, 0.52359879f, 2, 1},
    {{10150, 400, -9300, 1}, 0.52359879f, 6, 0},
    {{9300, 400, -8800, 1}, 0.52359879f, 7, 1},
    {{8450, 400, -8300, 1}, 0.52359879f, 4, 0},
    {{7950, 400, -7500, 1}, 0.52359879f, 2, 1},
    {{7450, 400, -6700, 1}, 0.52359879f, 7, 0},
    {{7250, 400, -5750, 1}, 0.52359879f, 3, 1},
    {{7050, 400, -4800, 1}, 0.52359879f, 5, 0},
    {{6850, 400, -3800, 1}, 0.52359879f, 1, 1},
};

void createStage17Effect()
{
    Stage17Effect *current = (Stage17Effect *)createTask(updateStage17Effect, 23000,
                                                       sizeof(Stage17Effect), "St17StageEffect");
    unsigned i;
    current->alternate = drawStage17Effect;
    current->group = 17;
    current->timer = 0;
    current->phase = 0;
    resourcePool.allocate((void **)&current->beams, 18 * sizeof(RotatingBeam));
    for (i = 0; i < 18; ++i) {
        current->beams[i].unknown0 = 0;
        current->beams[i].pitch = -1.5707964f + stage17Beams[i].tilt;
        current->beams[i].yaw = stage17Beams[i].heading * 0.78539819f;
        current->beams[i].roll = 0;
        current->beams[i].unknown14 = 0;
    }
}

void updateStage17Effect(void *data)
{
    Stage17Effect *current = (Stage17Effect *)data;
    unsigned i;
    ++current->timer;
    if (current->timer > 60) {
        current->timer = 0;
        current->phase ^= 1;
    }
    if (areaIsActive(&stage17Beams[0].position, 0)) {
        for (i = 0; i < 18; ++i) {
            current->beams[i].roll = wrapAngle(current->beams[i].roll + 0.0017453292f);
            if (!stage17Beams[i].reverse)
                current->beams[i].yaw = wrapAngle(current->beams[i].yaw + 0.0087266462f);
            else
                current->beams[i].yaw = wrapAngle(current->beams[i].yaw - 0.0087266462f);
        }
    }
    drawStage17Effect(data);
}

void drawStage17Effect(void *data)
{
    Stage17Effect *current = (Stage17Effect *)data;
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    unsigned colors[2], i;
    effectView(0, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    if (stageSignals & EndStage) {
        resourcePool.release((void **)&current->beams);
        destroyTask(current);
        return;
    }
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = 96.5f / 256;
    face[2].v = face[3].v = 127.5f / 256;
    face[0].u = face[2].u = 160.5f / 256;
    face[1].u = face[3].u = 191.5f / 256;
    if (!current->phase)
        colors[0] = (current->timer << 24) | 0x800000;
    else
        colors[0] = ((60 - current->timer) << 24) | 0x800000;
    if (!current->phase)
        colors[1] = ((60 - current->timer) << 24) | 0x800000;
    else
        colors[1] = (current->timer << 24) | 0x800000;
    for (i = 0; i < 25; ++i) {
        if (areaIsActive(&stage17BlinkingLights[i].position, 0)) {
            world.rows[3].x = FLOAT_COMPONENT(stage17BlinkingLights[i].position.x);
            world.rows[3].y = -stage17BlinkingLights[i].position.y;
            world.rows[3].z = FLOAT_COMPONENT(stage17BlinkingLights[i].position.z);
            face[0].x = -50;
            face[0].y = -50;
            face[1].x = 50;
            face[1].y = -50;
            face[2].x = -50;
            face[2].y = 50;
            face[3].x = 50;
            face[3].y = 50;
            face[0].color = face[1].color = face[2].color = face[3].color = colors[!stage17BlinkingLights[i].phase];
            test = ApiVector4(0, 0, 0, 1);
            SUBMIT_CUT_QUAD(world, viewMatrix, test, face, BlendOne, 2);
        }
    }
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 127.5f / 256;
    face[0].u = face[2].u = 192.5f / 256;
    face[1].u = face[3].u = 223.5f / 256;
    face[0].color = face[1].color = 0x10800080;
    face[2].color = face[3].color = 0x10808000;
    Vec4 corners[8];
    corners[0].x = corners[2].x = 100;
    corners[1].x = corners[3].x = -100;
    corners[0].y = corners[1].y = 100;
    corners[2].y = corners[3].y = -100;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = -3000;
    corners[0].w = corners[1].w = corners[2].w = corners[3].w = 1;
    corners[4].x = corners[6].x = 50;
    corners[5].x = corners[7].x = -50;
    corners[4].y = corners[5].y = 50;
    corners[6].y = corners[7].y = -50;
    corners[4].z = corners[5].z = corners[6].z = corners[7].z = 0;
    corners[4].w = corners[5].w = corners[6].w = corners[7].w = 1;
    if (areaIsActive(&stage17Beams[0].position, 0)) {
        for (i = 0; i < 18; ++i) {
            apiYawPitchRoll(&world, current->beams[i].yaw, current->beams[i].pitch, current->beams[i].roll);
            world.rows[3].x = FLOAT_COMPONENT(stage17Beams[i].position.x);
            world.rows[3].y = -stage17Beams[i].position.y;
            world.rows[3].z = FLOAT_COMPONENT(stage17Beams[i].position.z);
            for (int side = 0; side < 4; ++side) {
                int indices[4];
                switch (side) {
                case 0:
                    indices[0] = 0;
                    indices[1] = 1;
                    indices[2] = 4;
                    indices[3] = 5;
                    break;
                case 1:
                    indices[0] = 1;
                    indices[1] = 3;
                    indices[2] = 5;
                    indices[3] = 7;
                    break;
                case 2:
                    indices[0] = 3;
                    indices[1] = 2;
                    indices[2] = 7;
                    indices[3] = 6;
                    break;
                case 3:
                    indices[0] = 2;
                    indices[1] = 0;
                    indices[2] = 6;
                    indices[3] = 4;
                }
                int outside[4];
                for (int j = 0; j < 4; ++j) {
                    face[j].x = corners[indices[j]].x;
                    face[j].y = -corners[indices[j]].y;
                    face[j].z = corners[indices[j]].z;
                    test.x = FLOAT_COMPONENT(face[j].x);
                    test.y = FLOAT_COMPONENT(face[j].y);
                    test.z = FLOAT_COMPONENT(face[j].z);
                    test.w = 1;
                    apiTransform4(&test, &test, &world);
                    apiTransform4(&test, &test, &viewMatrix);
                    outside[j] = rejectEffect(0, test);
                }
                if (outside[0] && outside[1] && outside[2] && outside[3])
                    continue;
                beginEffect(0);
                appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
                appendEffectFloat(test.z);
                appendEffectWord(2);
                appendEffectWord(WorldTextureFormat);
                appendEffectWord(sizeof(TexturedPoint));
                appendEffectMatrix(&world);
                APPEND_QUAD(face, APPEND_WORLD_VERTEX);
                endEffect();
            }
        }
    }
}
