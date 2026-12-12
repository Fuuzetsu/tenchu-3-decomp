#include "input.h"
#include "linkage.h"
#include "model_frame.h"
#include "model_motion.h"
#include "model_render.h"
#include "render.h"
#include "screen.h"
#include "skill_demo.h"
#include "stage.h"

DATA_SECTION ModelLights actorLights;
DATA_SECTION ModelLights legacyLights;
DATA_SECTION int modelFade = 0;

void setActorLights(const ModelLights *lights)
{
    actorLights = *lights;
}

void setLegacyLights(const ModelLights *lights)
{
    legacyLights = *lights;
}

void clearModelFade()
{
    modelFade = 0;
}

void setModelFade(int fade)
{
    if (fade < 0)
        fade = 0;
    if (fade > 256)
        fade = 256;
    modelFade = fade;
}

void drawActorMesh(ModelLighting *model, int mode, int option)
{
    int forceVisible = 0;
    Model *mesh;
    int i;
    int samples;
    for (i = 0; i < 2; ++i) {
        if (&playerActors[i]->lighting == model && (playerActors[i]->stateFlags & 8))
            forceVisible = 1;
    }
    mesh = model->instance;
    if (model && mesh) {
        ModelLights shading;
        float strength;
        if (gameMode == 7 || gameMode == 6 || gameMode == 11) {
            shading.radiusScale = 3.0f;
        } else {
            shading.radiusScale = 3.0f;
            nearestLights(model, &strength, &model->origin);
        }
        shading.nearest[0] = model->nearest[0];
        shading.nearest[1] = model->nearest[1];
        shading.nearest[2] = model->nearest[2];
        shading.nearest[3] = model->nearest[3];
        if (missionFlags & 1)
            shading.lightScale = 2.0f;
        else
            shading.lightScale = 5.0f;
        shading.specular = 0.05f;
        shading.ambient.x = model->ambient.x;
        shading.ambient.y = model->ambient.y;
        shading.ambient.z = model->ambient.z;
        shading.ambient.w = model->ambient.w / 127.0f;
        if (shading.ambient.x < 0.03f || shading.ambient.y < 0.03f ||
            shading.ambient.z < 0.03f || shading.ambient.w < 0.03f)
            mesh->lit = 0;
        else
            mesh->lit = 1;
        if (model->flags & 0x40000)
            shading.ambient.w = (256 - modelFade) / 256.0f;
        setActorLights(&shading);
        if (heldButtons[0] & WhiteButton)
            mesh->enableDetail(0);
        else
            mesh->enableDetail(1);
        if ((model->renderFlags & 0x800) && model->modelId == 54)
            mesh->forceDetail(3);
        mesh->setTextureSet(model->textureSet);
        samples = 100;
        if (model != &playerActors[0]->lighting && model != &playerActors[1]->lighting) {
            // The retail code discards the query result in a separate local.
            int result = mesh->queryResult();
        }
        if (samples < 8 && samples > 0)
            samples = 0;
        if (samples == -1)
            samples = mesh->visible;
        if (mesh->depth < 500.0f && mesh->depth > -500.0f)
            samples = 1;
        if (gameFlags & SplitScreen)
            samples = 1;
        if (heldButtons[0] & WhiteButton)
            samples = 1;
        if (mesh->clothEnabled)
            samples = 0;
        if (samples || (missionFlags & 1) || gameMode == 7 || gameMode == 11) {
            ApiVector3 minCorner(model->worldMin.x, -model->worldMax.y + 20.0f, model->worldMin.z);
            ApiVector3 maxCorner(model->worldMax.x, -model->worldMax.y, model->worldMax.z);
            if (!boundsOutsideView(minCorner, maxCorner) || (heldButtons[0] & WhiteButton) ||
                forceVisible || (gameFlags & GamePaused) || (gameFlags & SplitScreen)) {
                if (!(demoFlags & 1) && !(model->flags & 0x80))
                    mesh->drawShadowVolume();
            }
            if (model->flags & 0x20000) {
                if (!mesh->clothEnabled)
                    mesh->drawCamouflaged();
            } else {
                mesh->drawMesh();
            }
        } else {
            mesh->visible = 0;
        }
        if (model != &playerActors[0]->lighting && model != &playerActors[1]->lighting)
            mesh->beginQuery();
    }
}

void drawLegacyMesh(ModelLighting *model, int mode, void *base);
void recordLegacyModel(ModelLighting *model);

void renderLegacyModel(ModelLighting *model, int mode)
{
    int count = 0;
    void *mesh;
    unsigned modeFlags;
    if (model->drawType != 2) {
        if (!model->parent) {
            if (model->motionFlags & NoMotion)
                model->cameraDistanceSquared = distanceSquared(&drawCamera->eye, &model->position);
            else
                model->cameraDistanceSquared = distanceSquared(&drawCamera->eye, &model->origin) /
                                               (drawCamera->focalLength * 0.00125f);
        } else {
            model->cameraDistanceSquared = 10000.0f;
        }
    }
    // The discarded check affects register selection in VC7.1.
    if (model->base) {}
    mesh = model->base;
    if (model->renderFlags & 0x100) {
        int level = model->viewDetail[modelView] & 3;
        if (level <= 1)
            model->detailPart = modelResources[model->modelId].detailParts[level];
        else
            model->detailPart = -1;
    }
    if (model->modelId != previousModelId || model->modelId == 0x800) {
        if (model->modelId != 94 && model->modelId != 93)
            modelBufferIndex = (modelBufferIndex + 1) & 1;
    }
    drawLegacyMesh(model, mode, mesh);
    modeFlags = model->renderFlags;
}

void drawLegacyMesh(ModelLighting *model, int mode, void *base)
{
    if (model) {
        ApiMatrix world;
        ApiVector4 tmp;
        world.rows[0].x = model->transform.rows[0].x;
        world.rows[0].y = -model->transform.rows[0].y;
        world.rows[0].z = model->transform.rows[0].z;
        world.rows[0].w = model->transform.rows[0].w;
        world.rows[1].x = -model->transform.rows[1].x;
        world.rows[1].y = model->transform.rows[1].y;
        world.rows[1].z = -model->transform.rows[1].z;
        world.rows[1].w = model->transform.rows[1].w;
        world.rows[2].x = model->transform.rows[2].x;
        world.rows[2].y = -model->transform.rows[2].y;
        world.rows[2].z = model->transform.rows[2].z;
        world.rows[2].w = model->transform.rows[2].w;
        world.rows[3].x = model->transform.rows[3].x;
        world.rows[3].y = -model->transform.rows[3].y;
        world.rows[3].z = model->transform.rows[3].z;
        world.rows[3].w = model->transform.rows[3].w;
        SetTransform(WorldSlot, &world);
        LegacyModel *resource = model->legacy;
        if (resource) {
            ModelLights shading;
            float strength;
            Vec4 ambient;
            shading.radiusScale = 2.5f;
            shading.lightScale = 2.0f;
            shading.specular = 0.05f;
            if (gameMode != 7 && gameMode != 6 && gameMode != 11)
                nearestLights(model, &strength, &model->origin);
            else
                shading.radiusScale = 3.5f;
            shading.nearest[0] = model->nearest[0];
            shading.nearest[1] = model->nearest[1];
            shading.nearest[2] = model->nearest[2];
            shading.nearest[3] = model->nearest[3];
            scaleXYZ(&ambient, &model->lightScale, 1.0f / 128.0f);
            shading.colors[0].x = ambient.x;
            shading.colors[0].y = ambient.y;
            shading.colors[0].z = ambient.z;
            shading.colors[0].w = ambient.w / 127.0f;
            multiplyVector(&ambient, &ambientColors[model->ambientIndex], &ambient);
            interpolateVector(&model->ambient, &model->ambient, &ambient, 0.2f);
            shading.ambient.x = model->ambient.x;
            shading.ambient.y = model->ambient.y;
            shading.ambient.z = model->ambient.z;
            shading.ambient.w = model->ambient.w / 127.0f;
            setLegacyLights(&shading);
            resource->draw();
            recordLegacyModel(model);
        }
    }
}
