#include "cut_quad.h"
#include "eye_glow.h"
#include "view.h"

#define EYE_FACE(r) \
    quad[0].x = quad[2].x = -(r); \
    quad[1].x = quad[3].x = FLOAT_COMPONENT(r); \
    quad[0].y = quad[1].y = -(r); \
    quad[2].y = quad[3].y = FLOAT_COMPONENT(r); \
    quad[0].z = quad[1].z = quad[2].z = quad[3].z = 0

void renderEyeGlow(EyeGlow *eyes, int screen)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test, camera;
    float radius = 1.5f;
    int eye, count, sample;
    ScreenPoint line[2];
    TexturedPoint quad[4];
    effectView(screen, &viewMatrix);
    apiIdentity(&world);

    // Each eye contributes the midpoints of the two most recent segments.
    test = ApiVector4(0, 0, 0, 1);
    for (eye = 0; eye < 2; ++eye) {
        for (sample = 0; sample < 2; ++sample) {
            test.x += (eyes->history[eye][sample].x + eyes->history[eye][sample + 1].x) / 2;
            test.y += (-eyes->history[eye][sample].y + -eyes->history[eye][sample + 1].y) / 2;
            test.z += (eyes->history[eye][sample].z + eyes->history[eye][sample + 1].z) / 2;
        }
    }
    test /= float(eye * sample);
    test.w = 1;
    apiTransform4(&test, &test, &viewMatrix);
    if (!rejectEffect(screen, test)) {
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        appendEffectFloat(test.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        for (eye = 0, count = 0; eye < 2; ++eye) {
            for (sample = 0; sample < 2; ++sample) {
                line[0].x = FLOAT_COMPONENT(eyes->history[eye][sample].x);
                line[0].y = -eyes->history[eye][sample].y;
                line[0].z = FLOAT_COMPONENT(eyes->history[eye][sample].z);
                line[1].x = FLOAT_COMPONENT(eyes->history[eye][sample + 1].x);
                line[1].y = -eyes->history[eye][sample + 1].y;
                line[1].z = FLOAT_COMPONENT(eyes->history[eye][sample + 1].z);
                if (eyes->model->modelId == 31) {
                    line[0].color = (unsigned(eyes->alpha[sample] + 127) << 24) | 0xff0000;
                    line[1].color = (unsigned(eyes->alpha[sample + 1] * 2) << 24) | 0xff0000;
                } else {
                    line[0].color = (unsigned(eyes->alpha[sample] + 127) << 24) | 0xff6014;
                    line[1].color = (unsigned(eyes->alpha[sample + 1] * 2) << 24) | 0xff6014;
                }
                APPEND_SOLID_VERTEX(line[0]);
                APPEND_SOLID_VERTEX(line[1]);
                ++count;
            }
        }
        appendEffectWord(count);
        endEffect();
    }

    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    beginEffect(screen);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
    appendEffectFloat(test.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    for (eye = 0, count = 0; eye < 2; ++eye) {
        world.rows[3].x = FLOAT_COMPONENT(eyes->history[eye][0].x);
        world.rows[3].y = -eyes->history[eye][0].y;
        world.rows[3].z = FLOAT_COMPONENT(eyes->history[eye][0].z);
        test = ApiVector4(0, 0, 0, 1);
        apiTransform4(&test, &test, &world);
        apiTransform4(&test, &test, &viewMatrix);
        if (rejectEffect(screen, test))
            continue;
        EYE_FACE(radius);
        quad[0].u = quad[2].u = 224.5f / 256;
        quad[1].u = quad[3].u = quad[0].u + 31.0f / 256;
        quad[0].v = quad[1].v = 64.5f / 256;
        quad[2].v = quad[3].v = quad[0].v + 31.0f / 256;
        if (eyes->model->modelId == 31)
            quad[0].color = 0x20ff0000;
        else
            quad[0].color = 0x20ff6014;
        quad[1].color = quad[2].color = quad[3].color = quad[0].color;
        APPEND_WORLD_VERTEX(quad[0]);
        APPEND_WORLD_VERTEX(quad[1]);
        APPEND_WORLD_VERTEX(quad[3]);
        APPEND_WORLD_VERTEX(quad[2]);
        ++count;
    }
    appendEffectWord(count);
    endEffect();

    effectCameraPosition(screen, &camera);
    for (eye = 0; eye < 2; ++eye) {
        for (sample = 0; sample < 3; ++sample) {
            Vec4 position;
            float size;
            test = ApiVector4(0, 0, 0, 1);
            position.x = FLOAT_COMPONENT(camera.x);
            position.y = FLOAT_COMPONENT(camera.y);
            position.z = FLOAT_COMPONENT(camera.z);
            position.w = 1;
            subtractVector(&position, &position, &eyes->history[eye][0]);
            normalizedVector(&position, &position);
            scaleXYZ(&position, &position, radius * 0.25f * (sample + 1));
            addVector(&position, &eyes->history[eye][0], &position);
            world.rows[3].x = FLOAT_COMPONENT(position.x);
            world.rows[3].y = -position.y;
            world.rows[3].z = FLOAT_COMPONENT(position.z);
            if (sample == 0)
                size = radius * 0.968f;
            else if (sample == 1)
                size = radius * 0.866f;
            else
                size = radius * 0.661f;
            EYE_FACE(size);
            QUEUE_EFFECT_QUAD(screen, world, viewMatrix, test, quad, drawTextureQuad<BlendOne>, 6, continue);
        }
    }
}
