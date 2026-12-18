#include "xray.h"
#include "packet_api.h"
#include "projection.h"
#include "view.h"

// Each layer rebinds the same texture atlas.
#define BEGIN_XRAY_LAYER()                                         \
    packetCursor = resetPacketBlend(packetCursor);                  \
    packetCursor = packetStatePair(packetCursor, 1, 0);             \
    packetCursor = clearPacketTexture(packetCursor);                \
    packetCursor = setPacketTexture(packetCursor, 16);              \
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent)

#define PLACE_LAYER(depth)                                         \
    quad.position[0].x = quad.position[2].x =                        \
        0x8000 + fixedCoordinate(layer->x - layer->halfWidth);       \
    quad.position[1].x = quad.position[3].x =                        \
        0x8000 + fixedCoordinate(layer->x + layer->halfWidth);       \
    quad.position[0].y = quad.position[1].y =                        \
        0x8000 + fixedCoordinate((layer->y - layer->halfHeight) * viewports[0].scaleY); \
    quad.position[2].y = quad.position[3].y =                        \
        0x8000 + fixedCoordinate((layer->y + layer->halfHeight) * viewports[0].scaleY); \
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = depth; \
    quad.flags = FixedUV | EnableBlend;                              \
    quad.color[0].rgba = 0x80808080

// Texture coordinates and signed extents have four fractional bits.
#define SUBMIT_TILE(u0, v0, du, dv)                                 \
    quad.uv[0].u = quad.uv[2].u = u0;                                \
    quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + du;                 \
    quad.uv[0].v = quad.uv[1].v = v0;                                \
    quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + dv;                 \
    packetCursor = submitTexturedQuad(packetCursor, &quad)

void submitXRayBackground(XRay *effect, XRayLayer *layer)
{
    TexturedPacket quad;
    PLACE_LAYER(0xfffffd);
    quad.uv[0].u = quad.uv[2].u = xrayU[effect->type];
    quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + fixedCoordinate(xrayWidth[effect->type] - 1.0f);
    quad.uv[0].v = quad.uv[1].v = xrayV[effect->type];
    quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + fixedCoordinate(xrayHeight[effect->type] - 1.0f);
    switch (effect->type) {
    case 4:
        if (effect->life < 15) {
            quad.uv[0].u = quad.uv[2].u = quad.uv[0].u + fixedCoordinate(xrayWidth[effect->type]);
            quad.uv[1].u = quad.uv[3].u = quad.uv[0].u + fixedCoordinate(xrayWidth[effect->type] - 1.0f);
        }
        break;
    case 5:
        if (effect->life < 15) {
            quad.uv[0].v = quad.uv[1].v = quad.uv[0].v + fixedCoordinate(xrayHeight[effect->type]);
            quad.uv[2].v = quad.uv[3].v = quad.uv[0].v + fixedCoordinate(xrayHeight[effect->type] - 1.0f);
        }
        break;
    }
    packetCursor = submitTexturedQuad(packetCursor, &quad);
}

float xrayRotateX(float x, float y, float rotation)
{
    float range = squareRoot(x * x + y * y);
    float angle = wrapAngle(headingXZ(x, y) + rotation);
    return sine(angle) * range;
}

float xrayRotateY(float x, float y, float rotation)
{
    float range = squareRoot(x * x + y * y);
    float angle = wrapAngle(headingXZ(x, y) + rotation);
    return cosine(angle) * range;
}

#define ROTATED_X(x0, y0) (0x8000 + fixedCoordinate(layer->x + xrayRotateX(x0, y0, layer->angle)))
#define ROTATED_Y(x0, y0) (0x8000 + fixedCoordinate((layer->y + xrayRotateY(x0, y0, layer->angle)) * viewports[0].scaleY))

#define ROTATE_LAYER()                                                \
    float x0 = (-layer->halfWidth - layer->pivotX) * layer->scale;      \
    float x1 = (layer->halfWidth - layer->pivotX) * layer->scale;       \
    float topY = (-layer->halfHeight - layer->pivotY) * layer->scale;   \
    float bottom = (layer->halfHeight - layer->pivotY) * layer->scale;  \
    quad.position[0].x = ROTATED_X(x0, topY);                         \
    quad.position[1].x = ROTATED_X(x1, topY);                         \
    quad.position[2].x = ROTATED_X(x0, bottom);                       \
    quad.position[3].x = ROTATED_X(x1, bottom);                       \
    quad.position[0].y = ROTATED_Y(x0, topY);                         \
    quad.position[1].y = ROTATED_Y(x1, topY);                         \
    quad.position[2].y = ROTATED_Y(x0, bottom);                       \
    quad.position[3].y = ROTATED_Y(x1, bottom);                       \
    quad.position[0].z = quad.position[1].z = quad.position[2].z = quad.position[3].z = 0xfffffe; \
    quad.flags = FixedUV | EnableBlend;                                \
    quad.color[0].rgba = 0x80808080

void submitXRayMoving(XRay *effect, XRayLayer *layer)
{
    TexturedPacket quad;
    switch (effect->type) {
    case 5: return;
    }
    ROTATE_LAYER();
    switch (effect->type) {
    case 0: SUBMIT_TILE(3072, 3072, 1024, 1024); break;
    case 1: SUBMIT_TILE(16, 2496, 992, 576); break;
    case 2: SUBMIT_TILE(1264, 1024, 512, 768); break;
    case 3: SUBMIT_TILE(0, 2304, 512, 64); break;
    case 4: SUBMIT_TILE(768, 1792, 512, 768); break;
    case 6: SUBMIT_TILE(1264, 1792, 256, 256); break;
    }
}

void submitXRaySecond(XRay *effect, XRayLayer *layer)
{
    TexturedPacket quad;
    switch (effect->type) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        return;
    }
    ROTATE_LAYER();
    switch (effect->type) {
    case 0: SUBMIT_TILE(1040, 16, 736, 736); break;
    case 4: SUBMIT_TILE(1272, 1816, -496, 720); break;
    }
}

#define SUBMIT_BORDER(left, right, top, bottom)                      \
    frame.position[0].x = frame.position[2].x = left;              \
    frame.position[1].x = frame.position[3].x = right;             \
    frame.position[0].y = frame.position[1].y = top;               \
    frame.position[2].y = frame.position[3].y = bottom;            \
    packetCursor = submitSolidQuad(packetCursor, &frame)

void submitXRayMask(XRay *effect, XRayLayer *layer)
{
    TexturedPacket quad;
    struct Border : SolidPacket { unsigned unused[5]; } frame;
    PLACE_LAYER(0xffffff);
    switch (effect->type) {
    case 0:
    case 1:
    case 2:
    case 4:
        SUBMIT_TILE(16, 16, 992, 992);
        break;
    case 6:
        SUBMIT_TILE(3080, 2056, 1008, 1008);
        break;
    }

    switch (effect->type) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        // The original leaves the solid packet flags untouched.
        frame.position[0].z = frame.position[1].z = frame.position[2].z = frame.position[3].z = 0xffffff;
        frame.color.rgba = 0x80000000;
        SUBMIT_BORDER(0x6c00, 0x8000 + fixedCoordinate(layer->x - layer->halfWidth), 0x7900, 0x8700);
        SUBMIT_BORDER(0x8000 + fixedCoordinate(layer->x + layer->halfWidth), 0x9400, 0x7900, 0x8700);
        SUBMIT_BORDER(0x6c00, 0x9400, 0x7900,
                      0x8000 + fixedCoordinate((layer->y - layer->halfHeight) * viewports[0].scaleY));
        SUBMIT_BORDER(0x6c00, 0x9400,
                      0x8000 + fixedCoordinate((layer->y + layer->halfHeight) * viewports[0].scaleY), 0x8700);
        break;
    }
}

void drawXRayBackground(XRay *effect, XRayLayer *layer)
{
    BEGIN_XRAY_LAYER();
    submitXRayBackground(effect, layer);
    packetCursor = packetState(packetCursor, 1);
}

void drawXRayMoving(XRay *effect, XRayLayer *layer)
{
    BEGIN_XRAY_LAYER();
    submitXRayMoving(effect, layer);
    packetCursor = packetState(packetCursor, 1);
}

void drawXRaySecond(XRay *effect, XRayLayer *layer)
{
    BEGIN_XRAY_LAYER();
    submitXRaySecond(effect, layer);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}

void drawXRayMask(XRay *effect, XRayLayer *layer)
{
    BEGIN_XRAY_LAYER();
    submitXRayMask(effect, layer);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}
