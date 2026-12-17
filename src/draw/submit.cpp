#include "draw_queue.h"

// Truncate the subpixel part before removing the packet coordinate origin.
// Vertical positions are in field lines. Depth is shared by all four corners.
#define SCREEN_X(p) (((p).x >> 4) - 1728.0f)
#define SCREEN_Y(p) ((((p).y >> 4) - 1936.0f) * 2.0f + 16.0f)
#define SCREEN_Z(p) ((p).z / 150994944.0f)
#define TEXEL(t, size) ((float)((t) >> 4) / (size))
#define LAST_TEXEL(t, size) ((float)(((t) >> 4) - 1) / (size))

void DrawQueue::texturedQuad(const TexturedPacket *packet)
{
    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = Strip;
    command->vertexCount = 4;
    TextureVertex *v = command->textured;
    command->texture = selected;
    if (packet->flags & EnableBlend)
        command->blend = blend;
    else
        command->blend = Opaque;
    command->reservedState[0] = reservedState[0];
    command->reservedState[1] = reservedState[1];
    if (packet->flags & SmoothShading)
        command->shade = Gouraud;
    else
        command->shade = Flat;

    v[0].x = SCREEN_X(packet->position[0]);
    v[0].y = SCREEN_Y(packet->position[0]);
    v[0].u = TEXEL(packet->uv[0].u, width);
    v[0].v = TEXEL(packet->uv[0].v, height);
    v[1].x = SCREEN_X(packet->position[1]);
    v[1].y = SCREEN_Y(packet->position[1]);
    v[1].u = TEXEL(packet->uv[1].u, width);
    v[1].v = TEXEL(packet->uv[1].v, height);
    v[2].x = SCREEN_X(packet->position[2]);
    v[2].y = SCREEN_Y(packet->position[2]);
    v[2].u = TEXEL(packet->uv[2].u, width);
    v[2].v = TEXEL(packet->uv[2].v, height);
    v[3].x = SCREEN_X(packet->position[3]);
    v[3].y = SCREEN_Y(packet->position[3]);
    v[3].u = TEXEL(packet->uv[3].u, width);
    v[3].v = TEXEL(packet->uv[3].v, height);

    v[0].color = v[1].color = v[2].color = v[3].color =
        toARGB(packet->color[0].rgba);
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z =
        SCREEN_Z(packet->position[0]);
    insert(command, command->textured[0].z);
    ++count;
}

void DrawQueue::solidQuad(const SolidPacket *packet)
{
    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = SolidQuad;
    command->vertexCount = 4;
    ColorVertex *v = command->solid;
    command->texture = -1;
    if (packet->flags & EnableBlend)
        command->blend = blend;
    else
        command->blend = Opaque;
    command->reservedState[0] = reservedState[0];
    command->reservedState[1] = reservedState[1];
    if (packet->flags & SmoothShading)
        command->shade = Gouraud;
    else
        command->shade = Flat;

    v[0].x = SCREEN_X(packet->position[0]);
    v[0].y = SCREEN_Y(packet->position[0]);
    v[1].x = SCREEN_X(packet->position[1]);
    v[1].y = SCREEN_Y(packet->position[1]);
    v[2].x = SCREEN_X(packet->position[2]);
    v[2].y = SCREEN_Y(packet->position[2]);
    v[3].x = SCREEN_X(packet->position[3]);
    v[3].y = SCREEN_Y(packet->position[3]);

    v[0].color = v[1].color = v[2].color = v[3].color =
        toARGB(packet->color.rgba);
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z =
        SCREEN_Z(packet->position[0]);
    insert(command, command->solid[0].z);
    ++count;
}

void DrawQueue::shadedQuad(const TexturedPacket *packet)
{
    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = Strip;
    command->vertexCount = 4;
    TextureVertex *v = command->textured;
    command->texture = selected;
    if (packet->flags & EnableBlend)
        command->blend = blend;
    else
        command->blend = Opaque;
    command->reservedState[0] = reservedState[0];
    command->reservedState[1] = reservedState[1];
    if (packet->flags & SmoothShading)
        command->shade = Gouraud;
    else
        command->shade = Flat;

    v[0].x = SCREEN_X(packet->position[0]);
    v[0].y = SCREEN_Y(packet->position[0]);
    v[1].x = SCREEN_X(packet->position[1]);
    v[1].y = SCREEN_Y(packet->position[1]);
    v[2].x = SCREEN_X(packet->position[2]);
    v[2].y = SCREEN_Y(packet->position[2]);
    v[3].x = SCREEN_X(packet->position[3]);
    v[3].y = SCREEN_Y(packet->position[3]);

    if (packet->flags & FixedUV) {
        v[0].u = TEXEL(packet->uv[0].u, width);
        v[0].v = TEXEL(packet->uv[0].v, height);
        v[1].u = TEXEL(packet->uv[1].u, width);
        v[1].v = TEXEL(packet->uv[1].v, height);
        v[2].u = TEXEL(packet->uv[2].u, width);
        v[2].v = TEXEL(packet->uv[2].v, height);
        v[3].u = TEXEL(packet->uv[3].u, width);
        v[3].v = TEXEL(packet->uv[3].v, height);
    } else {
        v[0].u = packet->st[0].s / packet->color[0].q;
        v[0].v = packet->st[0].t / packet->color[0].q;
        v[1].u = packet->st[1].s / packet->color[1].q;
        v[1].v = packet->st[1].t / packet->color[1].q;
        v[2].u = packet->st[2].s / packet->color[2].q;
        v[2].v = packet->st[2].t / packet->color[2].q;
        v[3].u = packet->st[3].s / packet->color[3].q;
        v[3].v = packet->st[3].t / packet->color[3].q;
    }
    v[0].color = toARGB(packet->color[0].rgba);
    v[1].color = toARGB(packet->color[1].rgba);
    v[2].color = toARGB(packet->color[2].rgba);
    v[3].color = toARGB(packet->color[3].rgba);
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = SCREEN_Z(packet->position[0]);
    insert(command, command->textured[0].z);
    ++count;
}

void DrawQueue::sprite(const SpritePacket *packet)
{
    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = TexturedQuad;
    command->vertexCount = 4;
    TextureVertex *v = command->textured;
    command->texture = selected;
    if (packet->flags & EnableBlend)
        command->blend = blend;
    else
        command->blend = Opaque;
    command->reservedState[0] = reservedState[0];
    command->reservedState[1] = reservedState[1];
    if (packet->flags & SmoothShading)
        command->shade = Gouraud;
    else
        command->shade = Flat;

    v[0].x = v[2].x = SCREEN_X(packet->corners[0]);
    v[1].x = v[3].x = SCREEN_X(packet->corners[1]);
    v[0].y = v[1].y = SCREEN_Y(packet->corners[0]);
    v[2].y = v[3].y = SCREEN_Y(packet->corners[1]);
    v[0].u = v[2].u = TEXEL(packet->uv[0].u, width);
    v[1].u = v[3].u = LAST_TEXEL(packet->uv[1].u, width);
    v[0].v = v[1].v = TEXEL(packet->uv[0].v, height);
    v[2].v = v[3].v = LAST_TEXEL(packet->uv[1].v, height);
    v[0].color = v[1].color = v[2].color = v[3].color = toARGB(packet->rgba);
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = SCREEN_Z(packet->corners[0]);
    insert(command, command->textured[0].z);
    ++count;
}

void DrawQueue::rectangle(const RectPacket *packet)
{
    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = SolidQuad;
    command->vertexCount = 4;
    ColorVertex *v = command->solid;
    command->texture = -1;
    if (packet->flags & EnableBlend)
        command->blend = blend;
    else
        command->blend = Opaque;
    command->reservedState[0] = 0;
    command->reservedState[1] = 0;
    if (packet->flags & SmoothShading)
        command->shade = Gouraud;
    else
        command->shade = Flat;

    v[0].x = v[2].x = SCREEN_X(packet->corners[0]);
    v[1].x = v[3].x = SCREEN_X(packet->corners[1]);
    v[0].y = v[1].y = SCREEN_Y(packet->corners[0]);
    v[2].y = v[3].y = SCREEN_Y(packet->corners[1]);
    v[0].color = v[1].color = v[2].color = v[3].color = toARGB(packet->rgba);
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = SCREEN_Z(packet->corners[0]);
    insert(command, command->solid[0].z);
    ++count;
}

void DrawQueue::fanPoint(const FanPoint *point)
{
    if (fanCount == 0) {
        fan[0].x = SCREEN_X(point->position);
        fan[0].y = SCREEN_Y(point->position);
        fan[0].z = SCREEN_Z(point->position);
        fan[0].u = TEXEL(point->uv.u, width);
        fan[0].v = LAST_TEXEL(point->uv.v, height);
        fan[0].color = toARGB(point->rgba);
        fan[0].rhw = 1.0f;
        ++fanCount;
        return;
    }
    if (fanCount == 1) {
        fan[1].x = SCREEN_X(point->position);
        fan[1].y = SCREEN_Y(point->position);
        fan[1].z = SCREEN_Z(point->position);
        fan[1].u = TEXEL(point->uv.u, width);
        fan[1].v = LAST_TEXEL(point->uv.v, height);
        fan[1].color = toARGB(point->rgba);
        fan[1].rhw = 1.0f;
        ++fanCount;
        return;
    }

    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = Triangle;
    command->vertexCount = 3;
    TextureVertex *v = command->textured;
    command->texture = selected;
    if (point->flags & EnableBlend)
        command->blend = blend;
    else
        command->blend = Opaque;
    command->reservedState[0] = reservedState[0];
    command->reservedState[1] = reservedState[1];
    if (point->flags & SmoothShading)
        command->shade = Gouraud;
    else
        command->shade = Flat;

    // Keep the first point as a fan anchor and replace only the outer point.
    v[0] = fan[0];
    v[1] = fan[1];
    v[2].x = fan[1].x = SCREEN_X(point->position);
    v[2].y = fan[1].y = SCREEN_Y(point->position);
    v[2].z = fan[1].z = SCREEN_Z(point->position);
    v[2].u = fan[1].u = TEXEL(point->uv.u, width);
    v[2].v = fan[1].v = LAST_TEXEL(point->uv.v, height);
    v[2].color = fan[1].color = toARGB(point->rgba);
    v[2].rhw = fan[1].rhw = 1.0f;
    insert(command, command->textured[0].z);
    ++count;
}

void DrawQueue::screenQuad(const ScreenPoint *points)
{
    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = SolidQuad;
    command->vertexCount = 4;
    ColorVertex *v = command->solid;
    command->texture = -1;
    command->blend = blend;
    command->reservedState[0] = 0;
    command->reservedState[1] = 0;
    command->shade = Gouraud;

    v[0].x = points[0].x;
    v[0].y = points[0].y;
    v[0].z = points[0].z;
    v[1].x = points[1].x;
    v[1].y = points[1].y;
    v[1].z = points[1].z;
    v[2].x = points[2].x;
    v[2].y = points[2].y;
    v[2].z = points[2].z;
    v[3].x = points[3].x;
    v[3].y = points[3].y;
    v[3].z = points[3].z;

    v[0].color = points[0].color;
    v[1].color = points[1].color;
    v[2].color = points[2].color;
    v[3].color = points[3].color;
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    insert(command, command->solid[0].z);
    ++count;
}

void DrawQueue::screenSprite(const TexturedPoint *points)
{
    if (count >= Capacity)
        return;
    DrawCommand *command = &commands[count];
    command->type = Strip;
    command->vertexCount = 4;
    TextureVertex *v = command->textured;
    command->texture = selected;
    command->blend = blend;
    command->reservedState[0] = 0;
    command->reservedState[1] = 0;
    command->shade = Gouraud;

    v[0].x = points[0].x;
    v[0].y = points[0].y;
    v[0].z = points[0].z;
    v[1].x = points[1].x;
    v[1].y = points[1].y;
    v[1].z = points[1].z;
    v[2].x = points[2].x;
    v[2].y = points[2].y;
    v[2].z = points[2].z;
    v[3].x = points[3].x;
    v[3].y = points[3].y;
    v[3].z = points[3].z;

    v[0].u = points[0].u;
    v[0].v = points[0].v;
    v[1].u = points[1].u;
    v[1].v = points[1].v;
    v[2].u = points[2].u;
    v[2].v = points[2].v;
    v[3].u = points[3].u;
    v[3].v = points[3].v;
    v[0].color = points[0].color;
    v[1].color = points[1].color;
    v[2].color = points[2].color;
    v[3].color = points[3].color;
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
    insert(command, command->textured[0].z);
    ++count;
}
