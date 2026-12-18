#include "draw_queue.h"
#include "movie.h"

void DrawQueue::flush()
{
    int lastTexture = -1;
    unsigned shade = Flat;

    SetRenderState(DepthWriteEnable, 0);
    SetRenderState(DepthEnable, 0);
    SetRenderState(AlphaBlendEnable, 1);
    SetRenderState(AlphaTestEnable, 1);
    SetRenderState(CullMode, 0);

    unsigned saved[6];
    GetStageState(0, AlphaOp, &saved[0]);
    GetStageState(0, AlphaArg1, &saved[1]);
    GetStageState(0, AlphaArg2, &saved[2]);
    GetStageState(0, ColorOp, &saved[3]);
    GetStageState(0, ColorArg1, &saved[4]);
    GetStageState(0, ColorArg2, &saved[5]);

    SetStageState(0, AlphaOp, Modulate4x);
    SetStageState(0, AlphaArg1, UseTexture);
    SetStageState(0, AlphaArg2, UseDiffuse);
    SetStageState(0, ColorOp, Modulate);
    SetStageState(0, ColorArg1, UseTexture);
    SetStageState(0, ColorArg2, UseDiffuse);

    DrawCommand *command = first;
    while (command) {
        if (command->texture != lastTexture) {
            if (command->texture == -1)
                SetTexture(0, 0);
            else if (textures[command->texture])
                SetTexture(0, textures[command->texture]);
            else
                SetTexture(0, 0);
            lastTexture = command->texture;
        }

        switch (command->blend) {
        case Opaque:
            SetRenderState(AlphaBlendEnable, 0);
            break;
        case Translucent:
            SetRenderState(AlphaBlendEnable, 1);
            SetRenderState(SourceBlend, SourceAlpha);
            SetRenderState(DestinationBlend, InverseSourceAlpha);
            break;
        case Additive:
            SetRenderState(AlphaBlendEnable, 1);
            SetRenderState(SourceBlend, SourceAlpha);
            SetRenderState(DestinationBlend, BlendOne);
            break;
        case Subtractive:
            SetRenderState(AlphaBlendEnable, 1);
            SetRenderState(BlendOperation, ReverseSubtract);
            SetRenderState(SourceBlend, SourceAlpha);
            SetRenderState(DestinationBlend, BlendOne);
            break;
        case Clamped:
            SetStageState(0, AddressU, Clamp);
            SetStageState(0, AddressV, Clamp);
            SetRenderState(AlphaBlendEnable, 1);
            SetRenderState(SourceBlend, SourceAlpha);
            SetRenderState(DestinationBlend, InverseSourceAlpha);
            break;
        case MoviePass:
            // The rectangle only sets the sort depth. The movie owns its vertices.
            drawMovieFrame();
            command = command->next;
            continue;
        }

        if (shade != command->shade) {
            shade = command->shade;
            SetRenderState(ShadeMode, shade);
        }

        switch (command->type) {
        case Line:
            SetVertexShader(ColorFormat);
            DrawPrimitiveUP(LineList, 1, command->solid, sizeof(ColorVertex));
            break;
        case Triangle:
            SetVertexShader(TextureFormat);
            DrawPrimitiveUP(TriangleList, 1, command->textured, sizeof(TextureVertex));
            break;
        case Strip:
            SetVertexShader(TextureFormat);
            DrawPrimitiveUP(TriangleStrip, command->vertexCount - 2,
                            command->textured, sizeof(TextureVertex));
            break;
        case TexturedQuad:
            SetVertexShader(TextureFormat);
            DrawPrimitiveUP(TriangleStrip, 2, command->textured, sizeof(TextureVertex));
            break;
        case SolidQuad:
            SetStageState(0, AlphaOp, SelectArg2);
            SetStageState(0, ColorOp, SelectArg2);
            SetVertexShader(ColorFormat);
            DrawPrimitiveUP(TriangleStrip, 2, command->solid, sizeof(ColorVertex));
            SetStageState(0, AlphaOp, Modulate4x);
            SetStageState(0, ColorOp, Modulate);
            break;
        }

        switch (command->blend) {
        case Subtractive:
            SetRenderState(BlendOperation, Add);
            break;
        case Clamped:
            SetStageState(0, AddressU, Wrap);
            SetStageState(0, AddressV, Wrap);
            break;
        }
        command = command->next;
    }

    first = 0;
    count = 0;

    SetRenderState(DepthWriteEnable, 1);
    SetRenderState(DepthEnable, 1);
    SetRenderState(ShadeMode, Gouraud);
    SetStageState(0, AlphaOp, saved[0]);
    SetStageState(0, AlphaArg1, saved[1]);
    SetStageState(0, AlphaArg2, saved[2]);
    SetStageState(0, ColorOp, saved[3]);
    SetStageState(0, ColorArg1, saved[4]);
    SetStageState(0, ColorArg2, saved[5]);
}
