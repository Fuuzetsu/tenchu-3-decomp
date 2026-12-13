#include "effect_render.h"
#include "effect_vertices.h"
#include "lens_flare.h"
#include "linkage.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "view.h"

struct SunLayer {
    int radius, color;
    float distance;
    unsigned char tile;
};

DATA_SECTION SunLayer stage26Sun[] = {
    { 150, int(0xff408080),   0, 0 },
    { 150, 0x20408080,   0, 1 },
    { 300, 0x08408080,   0, 2 },
    {  35, 0x10408080, 160, 2 },
    {  10, 0x10408080, 220, 2 },
    {  15, 0x10408080, 280, 2 },
    {  35, 0x10408080, 340, 2 },
    {  25, 0x10408080, 360, 2 },
    {  10, 0x10408080, 380, 2 },
    {  15, 0x10408080, 410, 2 },
    { 100, 0x10408080, 430, 2 },
};

// Both passes in split screen use the first view matrix and effect queue.
// Only the camera used for placement and visibility changes.
void renderStage26Flare(Task *task, int view)
{
    Vec4 angles;
    angles.x = 0.2268928f;
    angles.y = 2.565634f;
    angles.z = 0;
    angles.w = 1;
    {
        ApiMatrix viewMatrix, world;
        ApiVector4 temp;
        TexturedPoint face[4];
        Camera *camera;
        Vec4 origin, delta, projected;
        effectView(0, &viewMatrix);
        apiInverse(&world, 0, &viewMatrix);
        world.rows[3].w = 1;
        face[0].z = face[1].z = face[2].z = face[3].z = 0;
        if (view != 2)
            camera = primaryCamera;
        else
            camera = secondaryCamera;
        origin.x = 0;
        origin.y = 0;
        origin.z = -500;
        origin.w = 1;
        rotateFlareVector(&origin, &origin, &angles);
        addDisplacement(&origin, &origin, &camera->eye);
        subtractPosition(&delta, &camera->target, &camera->eye);
        normalizeXYZ(&delta);
        offsetAlong(&projected, &camera->eye, &delta, 100);
        subtractPosition(&delta, &projected, &origin);
        normalizeXYZ(&delta);

        CollisionResult contact;
        Vec4 sightRay;
        CollisionBody eyeBody;
        Vec4 angle, cameraAngles;
        unsigned layer;
        contact.count = 0;
        subtractPosition(&sightRay, &origin, &camera->eye);
        normalizeXYZ(&sightRay);
        scaleXYZ(&sightRay, &sightRay, 700);
        copyVector(&eyeBody.position, &camera->eye);
        if (traceBody(&eyeBody, &sightRay, &contact, 0xffffff, 16) && contact.count)
            return;
        anglesBetween(&angle, &camera->eye, &origin);
        anglesBetween(&cameraAngles, &camera->eye, &camera->target);
        angle.x = wrapAngle(angle.x - cameraAngles.x);
        angle.y = wrapAngle(angle.y - cameraAngles.y);
        if (!(angle.y > -0.4f && angle.y < 0.4f && angle.x > -0.3f && angle.x < 0))
            return;
        if (angle.y < 0)
            angle.y *= -1;
        for (layer = 0; layer < sizeof(stage26Sun) / sizeof(SunLayer); ++layer) {
            offsetAlong(&projected, &origin, &delta, stage26Sun[layer].distance);
            world.rows[3].x = FLOAT_COMPONENT(projected.x);
            world.rows[3].y = -projected.y;
            world.rows[3].z = FLOAT_COMPONENT(projected.z);
            face[0].x = float(-stage26Sun[layer].radius);
            face[0].y = float(-stage26Sun[layer].radius);
            face[1].x = float(stage26Sun[layer].radius);
            face[1].y = float(-stage26Sun[layer].radius);
            face[2].x = float(-stage26Sun[layer].radius);
            face[2].y = float(stage26Sun[layer].radius);
            face[3].x = float(stage26Sun[layer].radius);
            face[3].y = float(stage26Sun[layer].radius);
            face[0].u = face[2].u = flareTiles[stage26Sun[layer].tile].u0 / 4096.0f;
            face[1].u = face[3].u = flareTiles[stage26Sun[layer].tile].u1 / 4096.0f;
            face[0].v = face[1].v = flareTiles[stage26Sun[layer].tile].v0 / 4096.0f;
            face[2].v = face[3].v = flareTiles[stage26Sun[layer].tile].v1 / 4096.0f;
            unsigned char alpha = (unsigned char)(stage26Sun[layer].color >> 24);
            alpha = (unsigned char)(alpha * (1 - angle.y / 0.4f) * 0.5f);
            face[0].color = ((stage26Sun[layer].color & 0xff0000) >> 16) |
                (stage26Sun[layer].color & 0xff00) | ((stage26Sun[layer].color & 255) << 16);
            face[0].color = face[1].color = face[2].color = face[3].color =
                (unsigned(alpha) << 24) | face[0].color;
            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS(drawOverlayQuad));
            appendEffectFloat(0);
            appendEffectWord(2);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_QUAD(face, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
}

void drawStage26Flare(void *data)
{
    Task *task = (Task *)data;
    if (stageSignals & EndStage) {
        destroyTask(task);
        return;
    }
    if (missionFlags & SceneRunning)
        return;
    if (!(gameFlags & SplitScreen)) {
        renderStage26Flare(task, 0);
    } else {
        renderStage26Flare(task, 1);
        renderStage26Flare(task, 2);
    }
}

void updateStage26Flare(void *data)
{
    Task *task = (Task *)data;
    drawStage26Flare(data);
}

void createStage26Flare()
{
    Task *task = createTask(updateStage26Flare, 23001, sizeof(Task), "St26LensFlare");
    task->alternate = drawStage26Flare;
    task->group = 17;
}
