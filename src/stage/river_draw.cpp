#include "effect_render.h"
#include "effect_vertices.h"
#include "stage26_river.h"

#define RIVER_POSITION(n, line, column) \
    v[n].x = FLOAT_COMPONENT(water->grid.points[(line) * (columns + 1) + column].x); \
    v[n].y = -water->grid.points[(line) * (columns + 1) + column].y; \
    v[n].z = FLOAT_COMPONENT(water->grid.points[(line) * (columns + 1) + column].z)

#define RIVER_COLOR(color) \
    (((color) & 0xff000000) | (((color) & 0xff0000) >> 16) | \
     ((color) & 0xff00) | (((color) & 0xff) << 16))

#define CHECK_POINT(n) \
    point.x = FLOAT_COMPONENT(v[n].x); \
    point.y = FLOAT_COMPONENT(v[n].y); \
    point.z = FLOAT_COMPONENT(v[n].z); \
    point.w = 1; \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &viewMatrix); \
    clipped[n] = rejectEffect(0, point)

// The first sort key is read before the first corner is transformed.
// The next pass inherits the previous pass's last transformed corner.
#define BEGIN_RIVER_GRID() \
    ApiMatrix viewMatrix, world, textureMatrix; \
    ApiVector4 point; \
    TexturedPoint v[4]; \
    int i, numQuads, row, c, clipped[4]; \
    effectView(0, &viewMatrix); \
    apiIdentity(&world); \
    v[0].z = v[1].z = v[2].z = v[3].z = 0; \
    apiIdentity(&textureMatrix)

void renderFallWater(FallWater *water, int screen)
{
    enum { columns = 18 };
    BEGIN_RIVER_GRID();
    textureMatrix.rows[2].y = -water->scroll;
#include "river_layer.inl"
    textureMatrix.rows[2].y = -water->fastScroll;
#include "river_layer.inl"
}

void renderStage26River(Stage26River *water, int screen)
{
    enum { columns = 8 };
    BEGIN_RIVER_GRID();
    textureMatrix.rows[2].y = -water->scroll;
#include "river_layer.inl"
    textureMatrix.rows[2].y = -water->fastScroll;
#include "river_layer.inl"
}

void renderRiverEdge(RiverEdge *water, int screen)
{
    enum { columns = 8 };
    BEGIN_RIVER_GRID();
    textureMatrix.rows[2].y = -water->scroll;
#include "river_layer.inl"
    textureMatrix.rows[2].y = -water->fastScroll;
#include "river_layer.inl"
}

void renderRiverLip(RiverLip *water, int screen)
{
    enum { columns = 6 };
    BEGIN_RIVER_GRID();
    textureMatrix.rows[2].y = -water->scroll;
#include "river_layer.inl"
}
