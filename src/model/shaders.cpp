#include "model_render.h"
#include "render.h"

enum VertexElement {
    Float2 = 0x22, Float3 = 0x32, PackedColor = 0x40, Short4 = 0x45
};

#define STREAM(index) (0x20000000 | (index))
#define INPUT(slot, format) (0x40000000 | ((format) << 16) | (slot))
#define END_INPUT 0xffffffffu

int Model::initShaders()
{
    if (actorShader)
        return 1;

    // These are automatic arrays in the Xbox build. Each include expands
    // to a program assembled from the corresponding model/shaders/*.vsh.
    unsigned farProgramCode[] = {
#include "distant.inc"
    };
    unsigned actor[] = {
#include "actor.inc"
    };
    unsigned blendVertexCode[] = {
#include "key_blend.inc"
    };
    unsigned shadowVertexProgram[] = {
#include "shadow.inc"
    };
    unsigned posedProgram[] = {
#include "pose.inc"
    };
    unsigned camouflageVs[] = {
#include "camouflage.inc"
    };
    unsigned legacy[] = {
#include "legacy.inc"
    };
    unsigned tintCode[] = {
#include "highlight.inc"
    };
    unsigned colorVsCode[] = {
#include "vertex_color.inc"
    };

    // Positions, normals and UVs are interleaved. Joint offsets and
    // weights use a second stream. A blend adds the other key's vertices.
    unsigned actorVertices[] = {
        STREAM(0), INPUT(0, Float3), INPUT(1, Float3), INPUT(2, Float2),
        STREAM(1), INPUT(3, Short4), INPUT(4, Float3), END_INPUT
    };
    unsigned blendDecl[] = {
        STREAM(0), INPUT(0, Float3), INPUT(1, Float3), INPUT(2, Float2),
        STREAM(1), INPUT(3, Short4), INPUT(4, Float3),
        STREAM(2), INPUT(5, Float3), INPUT(6, Float3), INPUT(7, Float2), END_INPUT
    };
    unsigned propLayout[] = {
        STREAM(0), INPUT(0, Float3), INPUT(1, Float3), INPUT(2, Float2), END_INPUT
    };
    unsigned coloredLayout[] = {
        STREAM(0), INPUT(0, Float3), INPUT(1, PackedColor), INPUT(2, Float2), END_INPUT
    };

    if (CreateVertexShader(actorVertices, farProgramCode, &distantShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(actorVertices, actor, &actorShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(actorVertices, shadowVertexProgram, &shadowShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(blendDecl, blendVertexCode, &keyBlendShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(actorVertices, posedProgram, &poseShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(actorVertices, camouflageVs, &camouflageShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(propLayout, legacy, &legacyShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(propLayout, tintCode, &highlightShader, 0) < 0)
        return 0x80004005;
    if (CreateVertexShader(coloredLayout, colorVsCode, &vertexColorShader, 0) < 0)
        return 0x80004005;
    return 1;
}
