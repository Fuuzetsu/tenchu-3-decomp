#include "effect_surface.h"
#include "stage_props.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "packet_api.h"
#include "projection.h"
#include "view.h"

extern "C" float atan2f(float y, float x);

void submitPropDust(const PropDust *dust, int index)
{
    ApiMatrix view, world;
    ApiVector4 center;
    ScreenPoint vertex;
    effectView(0, &view);
    apiIdentity(&world);
    vertex.x = dust->point.x;
    vertex.y = 0.0f - dust->point.y;
    vertex.z = dust->point.z;
    // The retail path transforms a default-constructed vector here,
    // separate from the position actually submitted to the renderer.
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(0, center))
        return;
    vertex.color = ((unsigned)dust->alpha << 24) | 0x808080;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<PointList, InverseSourceAlpha>)));
    appendEffectFloat(center.z);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    appendEffectPosition(vertex.x, vertex.y, vertex.z);
    appendEffectWord(vertex.color);
    appendEffectWord(1);
    endEffect();
}

void drawShardShadow(const Vec4 *position, float floor, int frames)
{
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    if (frames < 60)
        return;
    world.rows[3].x = position->x;
    world.rows[3].y = -(floor - 3.0f);
    world.rows[3].z = position->z;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(0, center))
        return;
    v[0].x = 50.0f;
    v[0].z = 0.0f;
    v[1].z = 50.0f;
    v[1].x = 0.0f;
    v[2].z = -50.0f;
    v[2].x = 0.0f;
    v[3].x = -50.0f;
    v[3].z = 0.0f;
    v[0].y = v[1].y = v[2].y = v[3].y = 0.0f;
    v[0].u = v[2].u = 224.5f / 256.0f;
    v[1].u = v[3].u = 255.5f / 256.0f;
    v[0].v = v[1].v = 64.5f / 256.0f;
    v[2].v = v[3].v = 95.5f / 256.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x20000000;
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    appendEffectFloat(center.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);
    endEffect();
}

void orientEffectPoint(Vec4 *out, Vec4 *position, Vec4 *offset, const Vec4 *direction)
{
    struct {
        Vec4 origin;
        Matrix4 transform;
        Vec4 unit;
    } s;
    setOrigin(&s.origin);
    position->w = 0.0f;
    offset->w = 0.0f;
    normalizeIntoXYZ(&s.unit, direction);
    translateMatrix(&s.transform, &identity, offset);
    if (truncateFloat(s.unit.x * 10000.0f) == 0.0f ||
        truncateFloat(s.unit.y * 10000.0f) || truncateFloat(s.unit.z * 10000.0f))
        applyRotationX(&s.transform, &s.transform, atan2f(s.unit.z, s.unit.y));
    if (truncateFloat(s.unit.z * 10000.0f) == 0.0f ||
        truncateFloat(s.unit.y * 10000.0f) || truncateFloat(s.unit.x * 10000.0f))
        applyRotationZ(&s.transform, &s.transform, -atan2f(s.unit.x, s.unit.y));
    translateMatrix(&s.transform, &s.transform, position);
    applyMatrix(out, &s.transform, &s.origin);
}

struct ChipPacket {
    IntVec4 position[3];
    PacketColor color[3];
    unsigned char unknown48[0x28];
    unsigned flags;
    unsigned char unknown74[16];
};

#define COPY_CORNER(i)                                     \
    s.packet.position[i].x = s.screen[i].x;                 \
    s.packet.position[i].y = s.screen[i].y;                 \
    s.packet.position[i].z = s.screen[i].z;                 \
    s.packet.position[i].w = s.screen[i].w

void submitPropChips(PropChips *effect)
{
    struct {
        int j;
        IntVec4 screen[3];
        int outside[3];
        ChipPacket packet;
        int i;
        Vec4 world[3];
    } s;
    s.packet.flags = SmoothShading | EnableBlend;
    for (s.i = 0; s.i < 20; ++s.i) {
        for (s.j = 0; s.j < 3; ++s.j)
            orientEffectPoint(&s.world[s.j], &effect->positions[s.i], &effect->triangle[s.i][s.j],
                              &effect->direction[s.i]);
        setProjection(&activeView->viewProjection);
        for (s.j = 0; s.j < 3; ++s.j)
            s.outside[s.j] = projectOutside(&clipMin, &clipMax, &s.screen[s.j], &s.world[s.j]);
        if (s.outside[0] && s.outside[1] && s.outside[2]) {
            COPY_CORNER(0);
            COPY_CORNER(1);
            COPY_CORNER(2);
            s.packet.color[0].rgba = ((unsigned)effect->alpha[s.i] << 24) | 0x606060;
            s.packet.color[1].rgba = ((unsigned)effect->alpha[s.i] << 24) | 0x303030;
            s.packet.color[2].rgba = ((unsigned)effect->alpha[s.i] << 24) | 0x303030;
            packetCursor = passPacket(packetCursor, (unsigned)(unsigned long)&s.packet);
        }
    }
}
