#include "effect_render.h"
#include "effect_vertices.h"
#include "lens_flare.h"
#include "screen.h"
#include "view.h"

extern int effectViewIndex;

void rotateFlareVector(Vec4 *out, const Vec4 *point, const Vec4 *angles)
{
    Matrix4 rotation;
    rotateX(&rotation, &identity, angles->x);
    rotateY(&rotation, &rotation, angles->y);
    applyMatrix(out, &rotation, point);
}

void drawDirectionalEffect(int id, float strength, Vec4 *position, int fromCamera)
{
    Vec4 angles;
    if (!fromCamera)
        copyVector(&angles, position);
    else
        anglesBetween(&angles, &primaryCamera->eye, position);
    if (!(gameFlags & SplitScreen)) {
        renderLensFlare(0, id, strength, &angles);
    } else {
        renderLensFlare(1, id, strength, &angles);
        renderLensFlare(2, id, strength, &angles);
    }
}

void renderLensFlare(int view, int id, float strength, const Vec4 *angles)
{
    ApiMatrix billboard, viewMatrix;
    ApiVector4 temp;
    FlarePattern *pattern = &flarePatterns[id];
    Camera *viewpoint;
    TexturedPoint face[4];
    Vec4 origin, delta, projected;
    int j;

    if (view != 2) {
        effectView(0, &viewMatrix);
        effectViewIndex = 0;
        viewpoint = primaryCamera;
    } else {
        effectView(1, &viewMatrix);
        effectViewIndex = 1;
        viewpoint = secondaryCamera;
    }
    apiInverse(&billboard, 0, &viewMatrix);
    billboard.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    origin.x = 0;
    origin.y = 0;
    origin.z = -500;
    origin.w = 1;
    rotateFlareVector(&origin, &origin, angles);
    addDisplacement(&origin, &origin, &viewpoint->eye);

    // Spread the reflections from the light toward a point on the view axis.
    subtractPosition(&delta, &viewpoint->target, &viewpoint->eye);
    normalizeXYZ(&delta);
    offsetAlong(&projected, &viewpoint->eye, &delta, 100);
    subtractPosition(&delta, &projected, &origin);
    normalizeXYZ(&delta);
    for (j = 0; j < pattern->count; ++j) {
        offsetAlong(&projected, &origin, &delta, pattern->layers[j].distance);
        billboard.rows[3].x = FLOAT_COMPONENT(projected.x);
        billboard.rows[3].y = -projected.y;
        billboard.rows[3].z = FLOAT_COMPONENT(projected.z);
        face[0].x = -float(pattern->layers[j].radius);
        face[0].y = -float(pattern->layers[j].radius);
        face[1].x = float(pattern->layers[j].radius);
        face[1].y = -float(pattern->layers[j].radius);
        face[2].x = -float(pattern->layers[j].radius);
        face[2].y = float(pattern->layers[j].radius);
        face[3].x = float(pattern->layers[j].radius);
        face[3].y = float(pattern->layers[j].radius);
        face[0].u = face[2].u = flareTiles[pattern->layers[j].tile].u0 / 4096.0f;
        face[1].u = face[3].u = flareTiles[pattern->layers[j].tile].u1 / 4096.0f;
        face[0].v = face[1].v = flareTiles[pattern->layers[j].tile].v0 / 4096.0f;
        face[2].v = face[3].v = flareTiles[pattern->layers[j].tile].v1 / 4096.0f;
        unsigned char alpha = (unsigned char)(pattern->layers[j].color >> 24);
        int scaled = int(alpha * strength);
        if (scaled > 255)
            scaled = 255;
        alpha = (unsigned char)scaled;
        face[0].color = ((pattern->layers[j].color & 255) << 16) |
            (pattern->layers[j].color & 0xff00) | ((pattern->layers[j].color & 0xff0000) >> 16);
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(alpha) << 24) | face[0].color;
        beginEffect(effectViewIndex);
        switch (pattern->layers[j].subtract) {
        case 0:
            appendEffectWord(EFFECT_ADDRESS(drawOverlayQuad));
            break;
        case 1:
            appendEffectWord(EFFECT_ADDRESS(subtractOverlayQuad));
            break;
        default:
            appendEffectWord(EFFECT_ADDRESS(drawOverlayQuad));
        }
        appendEffectFloat(0);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&billboard);
        APPEND_QUAD(face, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
