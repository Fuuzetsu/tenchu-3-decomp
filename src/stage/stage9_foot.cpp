#include "cut_quad.h"
#include "lighting.h"
#include "mission_event.h"
#include "screen.h"
#include "stage9_boss.h"
#include "stage_callbacks.h"

void createStage9Foot(const Vec4 *position, float height, ModelLighting *model,
                      const Vec4 *center, unsigned char mode)
{
    Stage9Foot *current;
    float ratio, delta;
    if (height > position->y)
        return;
    current = (Stage9Foot *)createTask(updateStage9Foot, 23000, sizeof(Stage9Foot), "St09StageBossFoot");
    if (current) {
        current->alternate = drawStage9Foot;
        current->group = 17;
        height -= 0.5f;
        current->mode = mode;
        delta = height - position->y;
        jointPosition(&current->position[0], model, 8);
        ratio = (current->position[0].y - position->y) / 90;
        if (delta > 60 * ratio) {
            current->life = 25;
            current->count = 2;
            if (delta > 30 * ratio) {
                jointPosition(&current->position[0], model, 29);
                jointPosition(&current->position[1], model, 24);
                current->radius = 15;
                current->growth = 0.7f;
            } else {
                jointPosition(&current->position[0], model, 28);
                jointPosition(&current->position[1], model, 23);
                current->radius = 35;
                current->growth = 0.7f;
            }
            current->position[0].y = height;
            current->position[1].y = height;
            current->tile[0] = (unsigned char)randomBelow(4);
            current->tile[1] = (unsigned char)randomBelow(4);
        } else {
            current->life = 55;
            current->count = 1;
            current->position[0].y = height;
            current->radius = 50;
            current->growth = 0.7f;
            current->tile[0] = (unsigned char)randomBelow(4);
        }
        subtractPosition(&current->velocity, position, center);
        normalizeXYZ(&current->velocity);
        scaleXYZ(&current->velocity, &current->velocity, 3);
        current->velocity.y = 0;
    }
}

void updateStage9Foot(void *data)
{
    Stage9Foot *current = (Stage9Foot *)data;
    --current->life;
    current->radius += current->growth;
    if (current->count > 1) {
        addVector(&current->position[0], &current->position[0], &current->velocity);
        addVector(&current->position[1], &current->position[1], &current->velocity);
    } else {
        addVector(&current->position[0], &current->position[0], &current->velocity);
    }
    drawStage9Foot(data);
}

void drawStage9Foot(void *data)
{
    Stage9Foot *current = (Stage9Foot *)data;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask(current);
        return;
    }
    if ((missionFlags & SceneRunning) || getStageSwapCount())
        return;
    if (!(gameFlags & SplitScreen)) {
        renderStage9Foot(current);
    } else {
        // Both submissions use view zero in the Xbox build.
        renderStage9Foot(current);
        renderStage9Foot(current);
    }
}

void renderStage9Foot(Stage9Foot *foot)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(0, &viewMatrix);
    apiIdentity(&world);
    face[0].y = face[1].y = face[2].y = face[3].y = 0;
    face[0].v = face[1].v = 192.5f / 256;
    face[2].v = face[3].v = 223.5f / 256;
    for (int i = 0; i < foot->count; ++i) {
        face[0].u = face[2].u = (foot->tile[i] * 32 + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        world.rows[3].x = FLOAT_COMPONENT(foot->position[i].x);
        world.rows[3].y = -foot->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(foot->position[i].z);
        face[0].x = -foot->radius;
        face[0].z = -foot->radius;
        face[1].x = foot->radius;
        face[1].z = -foot->radius;
        face[2].x = -foot->radius;
        face[2].z = foot->radius;
        face[3].x = foot->radius;
        face[3].z = foot->radius;
        int alpha, scale;
        if (foot->count > 1) {
            alpha = 19;
            if (foot->life > alpha) {
                scale = alpha / 6;
                alpha = 6 - (foot->life - alpha);
                face[0].color = (unsigned(alpha * 8 * scale) << 24) | 0x202020;
            } else {
                face[0].color = (unsigned(foot->life * 8) << 24) | 0x202020;
            }
        } else {
            alpha = 39;
            if (foot->life > alpha) {
                scale = alpha / 16;
                alpha = 16 - (foot->life - alpha);
                face[0].color = (unsigned(alpha * 4 * scale) << 24) | 0x202020;
            } else {
                face[0].color = (unsigned(foot->life * 4) << 24) | 0x202020;
            }
        }
        face[1].color = face[2].color = face[3].color = face[0].color;
        test = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(0, world, viewMatrix, test, face, subtractTextureQuad, 6, continue);
    }
}
