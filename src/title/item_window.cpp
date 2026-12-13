#include "effect_render.h"
#include "effect_vertices.h"
#include "game_state.h"
#include "item_window.h"
#include "linkage.h"
#include "stage.h"
#include "view.h"

DATA_SECTION ItemWindow *itemWindow = 0;

// Each slat has four edges. Each pair of points runs from the window
// at Z=300 to the projected end of the light on the room surfaces.
#define WINDOW_BEAM(left, right)                        \
    { {left, -251, 300}, {left, -176, 59},              \
      {left, -155, 300}, {left, -81, 197},              \
      {right, -155, 300}, {right, -81, 197},            \
      {right, -251, 300}, {right, -176, 59} }

DATA_SECTION WindowPoint windowBeams[10][8] = {
    WINDOW_BEAM(82, 95), WINDOW_BEAM(63, 76), WINDOW_BEAM(43, 56),
    WINDOW_BEAM(23, 35), WINDOW_BEAM(4, 16), WINDOW_BEAM(-15, -3),
    WINDOW_BEAM(-35, -23), WINDOW_BEAM(-56, -44), WINDOW_BEAM(-76, -64),
    WINDOW_BEAM(-95, -83)
};

ItemWindow *startItemWindow()
{
    ItemWindow *window = (ItemWindow *)createTask(updateItemWindow, 23000, sizeof(ItemWindow), "winlt");
    if (window) {
        window->alternate = drawItemWindow;
        window->group = 17;
        window->closing = 0;
        window->u = 0;
        window->v = 0;
    }
    itemWindow = window;
    return itemWindow;
}

void stopItemWindow(ItemWindow *window)
{
    window->closing = 1;
}

void updateItemWindow(void *data)
{
    ItemWindow *window = (ItemWindow *)data;
    if (stageSignals & 1 || window->closing) {
        itemWindow = 0;
        destroyTask((Task *)data);
        return;
    }
    window->u += 0.01f;
    if (window->u >= 64)
        window->u -= 64;
    window->v -= 0.1f;
    if (window->v <= 0)
        window->v += 64;
    drawItemWindow(data);
}

void drawItemWindow(void *data)
{
    ItemWindow *window = (ItemWindow *)data;
    int i;
    Vec4 base;
    if (missionFlags & 1)
        return;
    for (i = 0; i < 10; ++i) {
        base.x = windowBeams[i][3].x;
        base.y = windowBeams[i][3].y;
        base.z = windowBeams[i][3].z;
        base.w = 1;
        drawWindowBeam(window, i, 0);
    }
}

void drawWindowBeam(ItemWindow *window, int index, int mode)
{
    ApiMatrix base, camera;
    ApiVector4 pos;
    float distance[2];
    Vec4 origin;
    int rejected[4];
    TexturedPoint vertices[4];
    int slot;
    float z;
    int face;
    effectView(0, &camera);
    apiIdentity(&base);
    for (face = 0; face < 4; ++face) {
        z = 0;
        for (slot = 0; slot < 4; ++slot) {
            vertices[slot].x = windowBeams[index][(slot + face * 2) % 8].x;
            vertices[slot].y = -windowBeams[index][(slot + face * 2) % 8].y;
            vertices[slot].z = windowBeams[index][(slot + face * 2) % 8].z;
            pos.x = vertices[slot].x;
            pos.y = vertices[slot].y;
            pos.z = vertices[slot].z;
            pos.w = 1;
            z += vertices[slot].z;
            apiTransform4(&pos, &pos, &base);
            apiTransform4(&pos, &pos, &camera);
            rejected[slot] = rejectEffect(0, pos);
        }
        z /= 4;
        if (!rejected[0] || !rejected[1] || !rejected[2] || !rejected[3]) {
            unsigned char alpha[4];
            origin.x = vertices[1].x;
            origin.y = vertices[1].y;
            origin.z = vertices[1].z;
            origin.w = 1;
            distance[0] = distanceXYZ(&primaryCamera->eye, &origin);
            origin.x = vertices[3].x;
            origin.y = vertices[3].y;
            origin.z = vertices[3].z;
            origin.w = 1;
            distance[1] = distanceXYZ(&primaryCamera->eye, &origin);
            if (!mode) {
                vertices[0].u = 0.245f;
                vertices[0].v = 0.245f;
                vertices[1].u = 0.245f;
                vertices[1].v = 0.495f;
                vertices[2].u = 0.495f;
                vertices[2].v = 0.245f;
                vertices[3].u = 0.495f;
                vertices[3].v = 0.495f;
            }
            alpha[0] = alpha[1] = 10;
            if (distance[0] < 100)
                alpha[0] = 0;
            else if (distance[0] < 300)
                alpha[0] = (int)((distance[0] - 100) * 0.005f * alpha[0]) & 255;
            if (distance[1] < 100)
                alpha[1] = 0;
            else if (distance[1] < 300)
                alpha[1] = (int)((distance[1] - 100) * 0.005f * alpha[1]) & 255;
            vertices[0].color = (alpha[0] << 24) | 0x07606060;
            vertices[2].color = (alpha[1] << 24) | 0x07606060;
            vertices[1].color = vertices[3].color = 0x808080;

            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            appendEffectFloat(z);
            appendEffectWord(8);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&base);
            APPEND_QUAD(vertices, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
}
