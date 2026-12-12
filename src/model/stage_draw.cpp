#include "model_frame.h"
#include "model_motion.h"
#include "render.h"
#include "screen.h"
#include "stage.h"

extern "C" int strcmp(const char *a, const char *b);

#define IDENTITY_MATRIX 1, 0, 0, 0,  0, 1, 0, 0,  0, 0, 1, 0,  0, 0, 0, 1
#define PART STAGE_PARTS(group)[part]
#define DRAW_STRIP() DrawIndexedPrimitive(TriangleStrip, PART.firstVertex, PART.vertexCount, \
                                          PART.firstIndex, PART.indexCount - 2)
#define ALPHA_BLEND()                                    \
    SetRenderState(DestinationBlend, InverseSourceAlpha); \
    SetRenderState(DepthWriteEnable, 1)
#define ADDITIVE_BLEND()                       \
    SetRenderState(DestinationBlend, BlendOne); \
    SetRenderState(DepthWriteEnable, 0)

// The first transparent section ends the immediate pass. The queued pass
// starts there and uses separate, persistent texture transforms.
#define DEFERRED 0
void StageMesh::draw()
{
#include "stage_pass.inl"
}
#undef DEFERRED

#define DEFERRED 1
void StageMesh::drawDeferred(unsigned startGroup, unsigned startPart)
{
#include "stage_pass.inl"
}
#undef DEFERRED
