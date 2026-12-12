#include "controller.h"
#include "model_motion.h"
#include "model_pool.h"
#include "model_render.h"
#include "screen.h"
#include "screen_capture.h"

void drawCamouflageCloth()
{
    for (int i = 0; i < 2; ++i) {
        Model *actor = activeCloth[i].owner;
        if (!activeCloth[i].device || !actor)
            continue;
        if (!actor->clothEnabled)
            continue;
        ApiVector3 cornerB, cornerA;
#define CORNER(out, index) \
        modelViewTransform = actor->bones[index].transform; \
        modelViewTransform.rows[3].y += 25.0f; \
        modelViewTransform.rows[3].z -= 10.0f; \
        modelViewTransform *= actor->world; \
        out.x = modelViewTransform.rows[3].x - actor->world.rows[3].x; \
        out.y = modelViewTransform.rows[3].y - actor->world.rows[3].y; \
        out.z = modelViewTransform.rows[3].z - actor->world.rows[3].z
        CORNER(cornerB, 7);
        CORNER(cornerA, 13);
#undef CORNER
        activeCloth[i].moveWorld(&actor->world);
        activeCloth[i].setCorners(&cornerA, &cornerB);
        activeCloth[i].setFloor(0);
        activeCloth[i].softPins = 1;
        if (!(gameFlags & GamePaused))
            activeCloth[i].step();

        apiIdentity(&modelViewTransform);
        modelViewTransform.rows[3].x = 0.0f;
        modelViewTransform.rows[3].y = 100.0f;
        modelViewTransform.rows[3].z = 50.0f;
        modelViewTransform *= actor->world;
        ApiVector4 light;
        light.x = modelViewTransform.rows[3].x - actor->world.rows[3].x;
        light.y = modelViewTransform.rows[3].y - actor->world.rows[3].y;
        light.z = modelViewTransform.rows[3].z - actor->world.rows[3].z;
        light.w = 500.0f;
        Vec4 ambientLight, diffuseColor, noLight;
        ambientLight.x = 0.1f;
        ambientLight.y = 0.1f;
        ambientLight.z = 0.1f;
        ambientLight.w = 1.0f;
        diffuseColor.x = 1.1f;
        diffuseColor.y = 1.1f;
        diffuseColor.z = 1.1f;
        diffuseColor.w = 1.0f;
        noLight.x = 0.0f;
        noLight.y = 0.0f;
        noLight.z = 0.0f;
        noLight.w = 1.0f;
        ApiVector4 darkPos(0, 0, 0, 1);
        activeCloth[i].shade(&ambientLight, &diffuseColor, &light, &noLight, &darkPos, &noLight, &darkPos);
    }
    if ((gameFlags & SplitScreen) && !isSessionConnected()) {
        for (int view = 0; view < 2; ++view) {
            for (int index = 0; index < 2; ++index) {
                Model *owner = activeCloth[index].owner;
                if (!activeCloth[index].device || !owner)
                    continue;
                if (!owner->clothEnabled)
                    continue;
                setModelViewport(view);
                activeCloth[index].viewCount = 2;
                if (view == 1)
                    activeCloth[index].rightView = 1;
                else
                    activeCloth[index].rightView = 0;
                owner->drawMesh();
                saveModelStates(activeCloth[index].device);
                activeCloth[index].drawCapture();
                restoreModelStates(activeCloth[index].device);
                setModelViewport(-1);
            }
        }
    } else {
        for (int slot = 0; slot < 2; ++slot) {
            Model *player = activeCloth[slot].owner;
            if (!activeCloth[slot].device || !player)
                continue;
            if (!player->clothEnabled)
                continue;
            activeCloth[slot].rightView = 0;
            activeCloth[slot].viewCount = 0;
            player->drawMesh();
            saveModelStates(activeCloth[slot].device);
            activeCloth[slot].drawCapture();
            restoreModelStates(activeCloth[slot].device);
        }
    }
}

void ModelAttachment::drawCapture()
{
    {
        ApiVector4 point;
        ApiMatrix viewTransform, projMatrix;
        float textureWidth = captureWidth;
        float textureHeight = captureHeight;
        if (viewCount)
            textureWidth /= viewCount;
        GetTransform(ViewSlot, &viewTransform);
        GetTransform(ProjectionSlot, &projMatrix);
        projMatrix = viewTransform * projMatrix;
        {
            struct {
                float stepY, stepX;
                float lastY, lastX;
                float firstY, firstX;
            } uv;
#define PROJECT(index, u, v) \
            point.x = mesh[index].x + transform.rows[3].x; \
            point.y = mesh[index].y + transform.rows[3].y; \
            point.z = mesh[index].z + transform.rows[3].z; \
            point.w = 1.0f; \
            apiTransform4(&point, &point, &projMatrix); \
            point.x /= point.w; \
            point.y /= point.w; \
            uv.u = point.x * 0.5f + 0.5f; \
            uv.v = (0.0f - point.y) * 0.5f + 0.5f; \
            uv.u *= textureWidth; \
            uv.v *= textureHeight
            PROJECT(0, firstX, firstY);
            PROJECT(vertexCount - 1, lastX, lastY);
#undef PROJECT
#define CLAMP_UV(x, y) \
            if (uv.x < 0.0f) uv.x = 0.0f; \
            if (uv.y < 0.0f) uv.y = 0.0f; \
            if (uv.x > textureWidth) uv.x = textureWidth; \
            if (uv.y > textureHeight) uv.y = textureHeight
            CLAMP_UV(firstX, firstY);
            CLAMP_UV(lastX, lastY);
#undef CLAMP_UV
            if (rightView) {
                uv.firstX += textureWidth;
                uv.lastX += textureWidth;
            }
            viewTransform.rows[3].x = 0.0f;
            viewTransform.rows[3].y = 0.0f;
            viewTransform.rows[3].z = 0.0f;
            uv.stepX = (uv.lastX - uv.firstX) / (columns - 1);
            uv.stepY = (uv.lastY - uv.firstY) / (rows - 1);
            for (int row = 0; row < rows; ++row) {
                for (int col = 0; col < columns; ++col) {
                    mesh[row * columns + col].u = col * uv.stepX + uv.firstX;
                    mesh[row * columns + col].v = row * uv.stepY + uv.firstY;
                }
            }
        }
    }
    bindScreenCapture();
    SetTransform(WorldSlot, &transform);
    SetRenderState(DepthEnable, 1);
    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(AlphaBlendEnable, 0);
    SetRenderState(LightingEnable, 0);
    SetRenderState(AlphaTestEnable, 0);
    SetStageState(0, AddressU, Clamp);
    SetStageState(0, AddressV, Clamp);
    SetVertexShader(WorldTextureFormat);
    DrawIndexedPrimitiveUP(TriangleList, 0, vertexCount, indexCount / 3, indices, Index16, mesh, sizeof(ClothVertex));
    SetStageState(0, AddressU, Wrap);
    SetStageState(0, AddressV, Wrap);
    SetTexture(0, 0);
}
