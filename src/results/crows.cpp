#include "block_pool.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "tesshu_scene.h"

// Indexed by the motion-bank word, starting with the two header words.
DATA_SECTION Vec4 crowPositions[7] = {
    {0, 0, 0, 1},
    {0, 0, 0, 1},
    {-27.409737f, -1142.1543f, -76.84681f, 1},
    {60.029697f, -1126.6877f, -48.8755f, 1},
    {-96.69714f, -1108.0122f, -29.580746f, 1},
    {79.31081f, -1110.6877f, -225.55133f, 1},
    {-153.99974f, -1081.3282f, 70.74722f, 1}
};

void updateCrow(void *data)
{
    Crow *bird = (Crow *)data;
    switch (bird->step) {
    case 0:
        if (loadActorModel(&bird->model, 80, 0))
            ++bird->step;
        break;
    case 1:
        initExternalMotion(&bird->model, bird->scene->motion, bird->track);
        bird->model.motionFlags |= HoldFinalFrame;
        copyVector(&bird->model.position, &crowPositions[bird->track]);
        ++bird->step;
    case 2:
        if (bird->scene->finished || (bird->model.motionFlags & ReachedLastFrame)) {
            ++bird->step;
            break;
        }
        advanceModelAnimation(&bird->model);
        drawActorModel(&bird->model, 2);
        break;
    case 3:
        releaseActorModel(&bird->model);
        destroyTask(bird);
        break;
    }
}

// A sixth motion drives the attachment. Only the feather is submitted.
void updateFeather(void *data)
{
    Feather *feather = (Feather *)data;
    switch (feather->step) {
    case 0:
        if (loadActorModel(&feather->crow, 80, 0))
            ++feather->step;
        break;
    case 1:
        initLegacyItem(&feather->model, (const int *)feather->mesh, 0, 492, 1);
        attachModel(&feather->model, &feather->crow, 5, 0);
        initExternalMotion(&feather->crow, feather->scene->motion, 7);
        feather->crow.motionFlags |= HoldFinalFrame;
        initExternalMotion(&feather->model, feather->scene->motion, 0);
        ++feather->step;
    case 2:
        if (feather->scene->finished || (feather->crow.motionFlags & ReachedLastFrame)) {
            ++feather->step;
            break;
        }
        if (feather->scene->frames)
            copyVector(&feather->crow.position, feather->positions++);
        advanceModelAnimation(&feather->crow);
        advanceModelAnimation(&feather->model);
        updateModelBounds(&feather->model);
        drawModel(&feather->model, 2);
        break;
    case 3:
        releaseLegacyModel(&feather->model);
        releaseActorModel(&feather->crow);
        resourcePool.release((PoolAddress *)&feather->texture);
        resourcePool.release((PoolAddress *)&feather->mesh);
        destroyTask(feather);
        break;
    }
}
