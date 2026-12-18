#include "draw_queue.h"

extern "C" void *memset(void *dest, int value, unsigned size);

DrawQueue::DrawQueue()
{
    memset(commands, 0, sizeof(commands));
    first = 0;
    selected = -1;
    blend = Translucent;
    reservedState[0] = 0;
    reservedState[1] = 0;
    count = 0;

    for (int slot = 0; slot < TextureCount; ++slot) {
        textures[slot] = 0;
        widths[slot] = 256;
        heights[slot] = 256;
    }
}

void DrawQueue::resetBlend()
{
    blend = Translucent;
}

// The port keeps these packet-state entry points even though they do nothing.
void DrawQueue::unusedState(unsigned) {}
void DrawQueue::unusedPair(unsigned, unsigned) {}

void DrawQueue::beginFan()
{
    fanCount = 0;
}

void DrawQueue::setBlend(unsigned alpha)
{
    blend = decodeBlend(alpha);
}

void DrawQueue::selectTexture(int slot)
{
    selected = slot;
    width = widths[selected];
    height = heights[selected];
}

void DrawQueue::clearTexture()
{
    selected = -1;
}

// Stop only at a strictly greater depth, keeping submission order for ties.
void DrawQueue::insert(DrawCommand *command, float depth)
{
    if (!first) {
        first = command;
        first->next = 0;
        return;
    }
    if (first->textured[0].z > depth) {
        command->next = first;
        first = command;
        return;
    }

    DrawCommand *current = first->next;
    DrawCommand *previous = first;
    while (current) {
        if (current->textured[0].z > depth) {
            previous->next = command;
            command->next = current;
            return;
        }
        previous = current;
        current = current->next;
    }
    previous->next = command;
    command->next = 0;
}

// The low byte encodes the four selectors of (A - B) * C + D.
Blend DrawQueue::decodeBlend(unsigned alpha)
{
    unsigned char a, b, c, d, fix;

    a = (unsigned char)alpha & 3;
    b = (unsigned char)(alpha >> 2) & 3;
    c = (unsigned char)(alpha >> 4) & 3;
    d = (unsigned char)(alpha >> 6) & 3;
    // The retail x86 build shifts a 32-bit value by 32. This unused read
    // survives even though no blend choice depends on the fixed coefficient.
#if defined(_MSC_VER) && _MSC_VER == 1310 && defined(_M_IX86)
    fix = (unsigned char)(alpha >> 32);
#else
    // x86 masks the shift count to five bits. Keep the host test defined.
    fix = (unsigned char)alpha;
#endif

    if (a == 0 && b == 0 && c == 0 && d == 0)
        return MoviePass;
    if (a == 0 && b == 2 && c == 0 && d == 1)
        return Additive;
    // Both subtract selectors map to reverse subtraction on Xbox.
    if (a == 2 && b == 1 && c == 0 && d == 1)
        return Subtractive;
    if (a == 2 && b == 0 && c == 0 && d == 1)
        return Subtractive;
    if (a == 2 && b == 2 && c == 2 && d == 2)
        return Clamped;
    return Translucent;
}

void DrawQueue::bindBase(int slot)
{
    SetTexture(0, textures[slot]);
}

void DrawQueue::bindDetail(int slot)
{
    SetTexture(1, textures[slot]);
}
