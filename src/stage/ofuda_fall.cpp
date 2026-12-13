#include "effect_surface.h"
#include "ofuda.h"
#include "stage.h"

Task *createOfudaEnd(Vec4 *position, short mode)
{
    FallingOfuda *ofuda = (FallingOfuda *)createTask(updateOfudaEnd, 23000, sizeof(FallingOfuda), "HudaE");
    int i;
    if (ofuda) {
        ofuda->alternate = drawOfudaEnd;
        ofuda->group = 17;
        copyVector(&ofuda->position, position);
        ofuda->mode = mode;
        setOrigin(&ofuda->direction);
        setOrigin(&ofuda->turn);
        ofuda->life = 30;
        ofuda->phase = 0;
        for (i = 0; i < 32; ++i) {
            ofuda->smoke.angle[i] = 0;
            ofuda->smoke.spin[i] = 0;
            ofuda->smoke.phase[i] = 0;
        }
    }
    return ofuda;
}

void updateOfudaEnd(void *task)
{
    FallingOfuda *ofuda = (FallingOfuda *)task;
    int i;
    float floorY;
    if ((stageSignals & EndStage) || !ofuda->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (ofuda->phase) {
    case 0:
        ofuda->velocity.x = (randomUnit() + -0.5f) * 3;
        ofuda->velocity.y = (randomUnit() + 0.5f) * 2;
        ofuda->velocity.z = (randomUnit() + -0.5f) * 3;
        ofuda->velocity.w = 0;
        ofuda->direction.x = (randomUnit() + -0.5f) * 6.2831855f;
        ofuda->direction.y = (randomUnit() + -0.5f) * 6.2831855f;
        ofuda->direction.z = (randomUnit() + -0.5f) * 6.2831855f;
        ofuda->direction.w = 0;
        ofuda->turn.x = (randomUnit() + -0.5f) * 0.05f;
        ofuda->turn.y = (randomUnit() + -0.5f) * 0.05f;
        ofuda->turn.z = (randomUnit() + -0.5f) * 0.05f;
        ofuda->turn.w = 0;
        ofuda->alpha = (unsigned char)(ofuda->life << 2);
        ++ofuda->phase;
        break;
    case 1:
        if (ofuda->velocity.y > 0.2f)
            ofuda->velocity.y -= 0.03f;
        ofuda->velocity.x += (randomUnit() + -0.5f) * 0.4f;
        ofuda->velocity.y += (randomUnit() + 1) * 0.03f;
        ofuda->velocity.z += (randomUnit() + -0.5f) * 0.4f;
        ofuda->turn.x = wrapAngle((randomUnit() + -0.5f) * 0.05f + ofuda->turn.x);
        ofuda->turn.y = wrapAngle((randomUnit() + -0.5f) * 0.05f + ofuda->turn.y);
        ofuda->turn.z = wrapAngle((randomUnit() + -0.5f) * 0.05f + ofuda->turn.z);
        ofuda->direction.x = wrapAngle(ofuda->direction.x + ofuda->turn.x);
        ofuda->direction.y = wrapAngle(ofuda->direction.y + ofuda->turn.y);
        ofuda->direction.z = wrapAngle(ofuda->direction.z + ofuda->turn.z);
        floorY = effectFloor(&ofuda->position, 0);
        if (ofuda->position.y >= floorY - 3) {
            ofuda->position.y = floorY - 3;
            ++ofuda->phase;
        }
        addVector(&ofuda->position, &ofuda->position, &ofuda->velocity);
        break;
    case 2:
        if (ofuda->life)
            --ofuda->life;
        ofuda->alpha = (unsigned char)(ofuda->life << 2);
        break;
    }
    for (i = 0; i < 4; ++i)
        copyVector(&ofuda->corners[i], &ofuda->position);
    ofuda->corners[0].x -= 3;
    ofuda->corners[0].z -= 9;
    ofuda->corners[1].x += 3;
    ofuda->corners[1].z -= 9;
    ofuda->corners[2].x -= 3;
    ofuda->corners[2].z += 9;
    ofuda->corners[3].x += 3;
    ofuda->corners[3].z += 9;
    for (i = 0; i < 4; ++i)
        alignEffectCorner(&ofuda->corners[i], &ofuda->position, &ofuda->corners[i], &ofuda->direction);
    if (ofuda->life < 30)
        updateOfudaSmoke(ofuda, &ofuda->smoke);
    drawOfudaEnd(task);
}
