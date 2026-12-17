#include "effect_render.h"
#include "effect_surface.h"
#include "effect_vertices.h"
#include "linkage.h"
#include "stage.h"
#include "stage_snow.h"
#include "view.h"

DATA_SECTION Vec4 trackCorners[4] = {
    {-5, 0, -15, 0}, {5, 0, -15, 0}, {-5, 0, 15, 0}, {5, 0, 15, 0}
};
DATA_SECTION Vec4 lastTrackPosition = {};
DATA_SECTION Vec4 lastTrackRotation = {};

SnowTracks *startSnowTracks(Actor *actor, float scale)
{
    SnowTracks *current = (SnowTracks *)createTask(updateSnowTracks, 8999, sizeof(SnowTracks), "Asiato");
    int i;
    if (current) {
        current->alternate = drawSnowTracks;
        current->group = 17;
        current->actor = actor;
        current->scale = scale;
        for (i = 0; i < 128; ++i) {
            current->age[i] = i * 6;
            current->grounded[i] = 0;
        }
    }
    return current;
}

void updateSnowTracks(void *data)
{
    int j;
    Vec4 origin;
    Matrix4 local;
    int index;
    SnowTracks *steps = (SnowTracks *)data;
    Vec4 corner;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }

    setOrigin(&origin);
    for (index = 0; index < 128; ++index) {
        if (!steps->age[index]) {
            if (index % 2)
                jointPosition(&steps->foot[index], &steps->actor->lighting, 30);
            else
                jointPosition(&steps->foot[index], &steps->actor->lighting, 25);
            steps->foot[index].w = 1;
            // Corners use the slot's previous slope. The ground query below
            // updates the normal for the next time this slot is used.
            for (j = 0; j < 4; ++j) {
                copyVector(&steps->corners[index][j], &steps->foot[index]);
                scaleXYZ(&corner, &trackCorners[j], steps->scale);
                translateMatrix(&local, &identity, &corner);
                rotateXYZ(&local, &local, &steps->actor->lighting.rotation);
                translateMatrix(&local, &local, &steps->foot[index]);
                applyMatrix(&steps->corners[index][j], &local, &origin);
                alignEffectCorner(&steps->corners[index][j], &steps->foot[index],
                                  &steps->corners[index][j], &steps->normal[index]);
            }
            steps->alpha[index] = 128;
            steps->grounded[index] = findEffectSlope(&steps->foot[index].y, steps->foot[index].x,
                steps->foot[index].y, steps->foot[index].z, &steps->normal[index]);
            if (lastTrackPosition.x == steps->actor->lighting.position.x &&
                lastTrackPosition.z == steps->actor->lighting.position.z &&
                lastTrackRotation.x == steps->actor->lighting.rotation.x &&
                lastTrackRotation.z == steps->actor->lighting.rotation.z)
                steps->grounded[index] = 0;
        }
        if (!(steps->age[index] % 4) && steps->alpha[index] >= 1)
            steps->alpha[index] -= 1;
        ++steps->age[index];
        if (steps->age[index] >= 768)
            steps->age[index] = 0;
    }
    copyVector(&lastTrackPosition, &steps->actor->lighting.position);
    copyVector(&lastTrackRotation, &steps->actor->lighting.rotation);
    drawSnowTracks(steps);
}

void drawSnowTracks(void *data)
{
    SnowTracks *steps = (SnowTracks *)data;
    renderSnowTracks(steps, 0);
    renderSnowTracks(steps, 1);
}

void renderSnowTracks(SnowTracks *steps, int shadow)
{
    int j, slot;
    TexturedPoint corners[4];
    ApiMatrix identityMatrix, view;
    ApiVector4 coord;
    effectView(0, &view);
    apiIdentity(&identityMatrix);
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    corners[0].u = corners[1].u = 128.5f / 256;
    corners[2].u = corners[3].u = 159.5f / 256;
    corners[0].v = corners[2].v = 0.5f / 256;
    corners[1].v = corners[3].v = 63.5f / 256;
    for (slot = 0; slot < 128; ++slot) {
        if (!steps->grounded[slot])
            continue;
        if (steps->actor->surface)
            continue;
        for (j = 0; j < 4; ++j) {
            corners[j].x = steps->corners[slot][j].x;
            corners[j].y = -steps->corners[slot][j].y;
            corners[j].z = steps->corners[slot][j].z;
            if (shadow)
                corners[j].y += 5;
        }
        coord.x = (corners[0].x + corners[1].x + corners[2].x + corners[3].x) / 4;
        coord.y = (corners[0].y + corners[1].y + corners[2].y + corners[3].y) / 4;
        coord.z = (corners[0].z + corners[1].z + corners[2].z + corners[3].z) / 4;
        coord.w = 1;
        apiTransform4(&coord, &coord, &identityMatrix);
        apiTransform4(&coord, &coord, &view);
        if (rejectEffect(0, coord))
            continue;
        if (!shadow)
            corners[0].color = (unsigned(steps->alpha[slot]) << 24) | 0x282020;
        else
            corners[0].color = (steps->alpha[slot] / 2) << 24;
        corners[1].color = corners[2].color = corners[3].color = corners[0].color;
        beginEffect(0);
        if (!shadow)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        appendEffectFloat(coord.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&identityMatrix);
        APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
