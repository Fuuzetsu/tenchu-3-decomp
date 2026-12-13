#include "bo_blood.h"
#include "cut_quad.h"

extern unsigned short bloodU[4][12], bloodV[4][12];

void renderBoSpray(BoBlood *effect, BoSpray *spray)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    for (int i = 0; i < 30; ++i) {
        if (spray->phase[i] < 3)
            continue;
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(spray->position[i].x);
        world.rows[3].y = -spray->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(spray->position[i].z);
        float radius = FLOAT_COMPONENT(spray->size[i]);
        if (i < 7)
            radius = radius * 5 / 6;
        face[0].x = -radius;
        face[1].x = 0;
        face[2].x = 0;
        face[3].x = FLOAT_COMPONENT(radius);
        face[0].y = 0;
        face[1].y = -radius;
        face[2].y = FLOAT_COMPONENT(radius);
        face[3].y = 0;
        face[0].u = face[1].u = (spray->tile[i] * 32.0f + 0.5f) / 256;
        face[2].u = face[3].u = face[0].u + 31.0f / 256;
        if (i < 7) {
            face[0].v = face[2].v = 32.5f / 256;
            face[1].v = face[3].v = 63.5f / 256;
        } else {
            face[0].v = face[2].v = 0.5f / 256;
            face[1].v = face[3].v = 31.5f / 256;
        }
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(spray->alpha[i]) << 24) | 0x400000;
        SUBMIT_CUT_QUAD(world, camera, test, face, InverseSourceAlpha, 2);
    }
}

void renderBoStreams(BoBlood *effect, BoStreams *spray)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(0, &camera);
    apiIdentity(&world);
    face[0].v = face[1].v = 192.5f / 256;
    face[2].v = face[3].v = 223.5f / 256;
    for (int i = 0; i < 5; ++i) {
        if (spray->phase[i] < 3)
            continue;
#define ENDPOINT(n, sample) \
        face[n].x = FLOAT_COMPONENT(spray->position[i][sample].x); \
        face[n].y = -spray->position[i][sample].y; \
        face[n].z = FLOAT_COMPONENT(spray->position[i][sample].z)
        ENDPOINT(0, 0);
        ENDPOINT(1, spray->length[i]);
        ENDPOINT(2, 0);
        ENDPOINT(3, spray->length[i]);
#undef ENDPOINT
        face[0].y += spray->size[i] * 1;
        face[1].y += spray->size[i] * 2;
        face[2].y -= spray->size[i] * 1;
        face[3].y -= spray->size[i] * 2;
        face[0].u = face[2].u = (spray->tile[i] * 32 + 96 + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(spray->alpha[i]) << 24) | 0x400000;
        test.x = (face[0].x + face[1].x + face[2].x + face[3].x) / 4;
        test.y = (face[0].y + face[1].y + face[2].y + face[3].y) / 4;
        test.z = (face[0].z + face[1].z + face[2].z + face[3].z) / 4;
        test.w = 1;
        SUBMIT_CUT_QUAD(world, camera, test, face, InverseSourceAlpha, 2);
    }
}

void renderBoMarks(BoMarks *marks)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    effectView(0, &camera);
    apiIdentity(&world);
    for (int i = 0; i < 6; ++i) {
        if (marks->phase[i] < 2)
            continue;
        test = ApiVector4(0, 0, 0, 1);
        int j;
        TexturedPoint face[4];
        for (j = 0; j < 4; ++j) {
            face[j].x = marks->corners[i][j].x;
            face[j].y = -marks->corners[i][j].y;
            face[j].z = marks->corners[i][j].z;
            face[j].y += 3;
            test.x += face[j].x;
            test.y += face[j].y;
            test.z += face[j].z;
        }
        test /= 4;
        test.w = 1;
#define MARK_TEXEL(n) \
        face[n].u = bloodU[n][marks->tile[i]] / 4096.0f; \
        face[n].v = bloodV[n][marks->tile[i]] / 4096.0f
        MARK_TEXEL(0);
        MARK_TEXEL(1);
        MARK_TEXEL(2);
        MARK_TEXEL(3);
#undef MARK_TEXEL
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(marks->alpha[i]) << 24) | 0x400000;
        SUBMIT_CUT_QUAD(world, camera, test, face, InverseSourceAlpha, 2);
    }
}

void renderBoSteam(BoSteam *steam)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(0, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[2].v = 32.5f / 256;
    face[1].v = face[3].v = 63.5f / 256;
    for (int i = 0; i < 10; ++i) {
        if (steam->phase[i] < 3)
            continue;
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(steam->position[i].x);
        world.rows[3].y = -steam->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(steam->position[i].z);
        face[0].x = -steam->size[i];
        face[1].x = 0;
        face[2].x = 0;
        face[3].x = FLOAT_COMPONENT(steam->size[i]);
        face[0].y = 0;
        face[1].y = -steam->size[i];
        face[2].y = FLOAT_COMPONENT(steam->size[i]);
        face[3].y = 0;
        face[0].u = face[1].u = (steam->tile[i] * 32.0f + 0.5f) / 256;
        face[2].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(steam->alpha[i] / 2) << 24) | 0x101010;
        SUBMIT_CUT_QUAD(world, camera, test, face, InverseSourceAlpha, 2);
    }
}
