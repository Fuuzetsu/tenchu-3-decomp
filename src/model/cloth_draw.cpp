#include "model_motion.h"
#include "model_pool.h"
#include "model_render.h"
#include "render.h"
#include "skill_demo.h"

extern "C" int strcmp(const char *a, const char *b);

void Model::drawAttachments()
{
    if (demoFlags & 1)
        return;
    SetTexture(0, 0);
    int i;
    for (i = 0; i < groupCount; ++i) {
        for (int material = 0; material < groups[i].materialCount; ++material) {
            if (!strcmp(groups[i].materials[material].name, "Cloth")) {
                SetTexture(0, groups[i].textures[textureSet][material]);
                break;
            }
        }
    }
    saveModelStates(device);
    SetRenderState(CullMode, 0);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(AlphaBlendEnable, 1);
    SetRenderState(SourceBlend, SourceAlpha);
    SetRenderState(DestinationBlend, InverseSourceAlpha);
    SetRenderState(AlphaTestEnable, 1);
    SetRenderState(LightingEnable, 0);
    apiIdentity(&modelViewTransform);
    SetTransform(WorldSlot, &modelViewTransform);
    SetRenderState(CullMode, CullCounterClockwise);
    ApiVector4 positions[3];
    for (i = 0; i < 3; ++i) {
        positions[i] = actorLights.positions[i];
        positions[i].w = 1.0f;
        apiTransform4(&positions[i], &positions[i], &world);
        positions[i].x -= world.rows[3].x;
        positions[i].y -= world.rows[3].y;
        positions[i].z -= world.rows[3].z;
        positions[i].w = actorLights.positions[i].w;
    }
    for (i = 0; i < attachmentCount; ++i) {
        attachments[i]->shade(&actorLights.ambient, &actorLights.colors[0], &positions[0],
                              &actorLights.colors[1], &positions[1], &actorLights.colors[2], &positions[2]);
        attachments[i]->draw();
    }
    SetRenderState(CullMode, CullClockwise);
    for (i = 0; i < attachmentCount; ++i) {
        attachments[i]->flipNormals();
        attachments[i]->shade(&actorLights.ambient, &actorLights.colors[0], &positions[0],
                              &actorLights.colors[1], &positions[1], &actorLights.colors[2], &positions[2]);
        attachments[i]->draw();
        attachments[i]->flipNormals();
    }
    restoreModelStates(device);
}

void ModelAttachment::shade(const Vec4 *ambient, const Vec4 *color0, const ApiVector4 *pos0,
                            const Vec4 *color1, const ApiVector4 *pos1, const Vec4 *color2, const ApiVector4 *pos2)
{
    ApiVector4 lightPositions[3];
    Vec4 lightColor[3];
    lightPositions[0].x = pos0->x;
    lightPositions[0].y = pos0->y;
    lightPositions[0].z = pos0->z;
    lightPositions[1].x = pos1->x;
    lightPositions[1].y = pos1->y;
    lightPositions[1].z = pos1->z;
    lightPositions[2].x = pos2->x;
    lightPositions[2].y = pos2->y;
    lightPositions[2].z = pos2->z;
    lightPositions[0].w = pos0->w;
    lightPositions[1].w = pos1->w;
    lightPositions[2].w = pos2->w;
    lightColor[0] = *color0;
    lightColor[1] = *color1;
    lightColor[2] = *color2;
    int vertex;
    for (vertex = 0; vertex < vertexCount; ++vertex) {
        ApiVector3 total(0, 0, 0), contribution;
        // The cloth path receives three lights but only sums the first two.
        int lightIndex;
        for (lightIndex = 0; lightIndex < 2; ++lightIndex) {
            ApiVector3 ray;
            float scale = 0.0f;
            ray.x = mesh[vertex].x - lightPositions[lightIndex].x;
            ray.y = mesh[vertex].y - lightPositions[lightIndex].y;
            ray.z = mesh[vertex].z - lightPositions[lightIndex].z;
            float distance = apiLength3(&ray);
            ray /= distance;
            float attenuation = apiDot3(&ray, &vertices[vertex].normal);
            if (attenuation < 0.0f)
                attenuation = 0.0f;
            contribution.x = lightColor[lightIndex].x * attenuation;
            contribution.y = lightColor[lightIndex].y * attenuation;
            contribution.z = lightColor[lightIndex].z * attenuation;
            if (distance > lightPositions[lightIndex].w)
                distance = lightPositions[lightIndex].w;
            attenuation = (lightPositions[lightIndex].w - distance) / lightPositions[lightIndex].w;
            attenuation *= attenuation;
            contribution *= attenuation;
            if (contribution.x > scale)
                scale = contribution.x;
            if (contribution.y > scale)
                scale = contribution.y;
            if (contribution.z > scale)
                scale = contribution.z;
            if (scale > 1.0f)
                contribution /= scale;
            total += contribution;
        }
        total.x += ambient->x;
        total.y += ambient->y;
        total.z += ambient->z;
        if (total.x < 0.0f)
            total.x = 0.0f;
        if (total.y < 0.0f)
            total.y = 0.0f;
        if (total.z < 0.0f)
            total.z = 0.0f;
        if (total.x > 1.0f)
            total.x = 1.0f;
        if (total.y > 1.0f)
            total.y = 1.0f;
        if (total.z > 1.0f)
            total.z = 1.0f;
        mesh[vertex].color = 0xff000000 | ((unsigned char)(total.x * 255) << 16) |
                             ((unsigned char)(total.y * 255) << 8) | (unsigned char)(total.z * 255);
    }
}

void ModelAttachment::flipNormals()
{
    for (int i = 0; i < vertexCount; ++i)
        vertices[i].normal *= -1.0f;
}

void ModelAttachment::draw()
{
    SetTransform(WorldSlot, &transform);
    SetVertexShader(WorldTextureFormat);
    DrawIndexedPrimitiveUP(TriangleList, 0, vertexCount, indexCount / 3, indices, Index16, mesh, sizeof(ClothVertex));
}
