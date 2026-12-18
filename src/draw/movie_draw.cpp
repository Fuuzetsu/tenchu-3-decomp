#include "movie.h"
#include "draw_queue.h"
#include "packet_api.h"

extern "C" void *memset(void *address, int value, unsigned bytes);

void queueMovie()
{
    if (movieFrameIndex > 0) {
        RectPacket packet;
        memset(&packet, 0, sizeof(packet));
        if (movieFullScreen)
            packet.corners[0].z = 0x04ffffff;
        else
            packet.corners[0].z = 0x00ffffff;
        packet.flags = EnableBlend;
        setPacketBlend(0, PacketMovieFrame);
        submitRectangle(0, &packet);
    }
}

struct MovieDrawState {
    unsigned lighting, fill, cull, depth, blend, yuv;
    unsigned addressU, addressV, colorOp, colorArg;
};

void drawMovieFrame()
{
    TextureVertex v[4];
    MovieDrawState saved;
    v[0].x = v[2].x = movieRect[0];
    v[1].x = v[3].x = movieRect[2];
    v[0].y = v[1].y = movieRect[1];
    v[2].y = v[3].y = movieRect[3];
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 0;
    v[1].u = v[3].u = (float)movieInfo.width;
    v[0].v = v[1].v = 0;
    v[2].v = v[3].v = (float)movieInfo.height;
    v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1;
    v[0].color = v[1].color = v[2].color = v[3].color = 0xffffffff;

    GetRenderState(LightingEnable, &saved.lighting);
    GetRenderState(FillMode, &saved.fill);
    GetRenderState(CullMode, &saved.cull);
    GetRenderState(DepthEnable, &saved.depth);
    GetRenderState(AlphaBlendEnable, &saved.blend);
    GetRenderState(YuvEnable, &saved.yuv);
    GetStageState(0, AddressU, &saved.addressU);
    GetStageState(0, AddressV, &saved.addressV);
    GetStageState(0, ColorOp, &saved.colorOp);
    GetStageState(0, ColorArg1, &saved.colorArg);

    SetRenderState(LightingEnable, 0);
    SetRenderState(FillMode, FillSolid);
    SetRenderState(CullMode, CullCounterClockwise);
    SetRenderState(DepthEnable, 0);
    SetRenderState(AlphaBlendEnable, 0);
    SetRenderState(YuvEnable, 1);
    SetStageState(0, AddressU, Clamp);
    SetStageState(0, AddressV, Clamp);
    SetStageState(0, ColorOp, SelectArg1);
    SetStageState(0, ColorArg1, UseTexture);
    SetTexture(0, movieTextures[movieTarget]);
    SetVertexShader(TextureFormat);
    DrawPrimitiveUP(TriangleStrip, 2, v, sizeof(TextureVertex));
    SetTexture(0, 0);

    SetRenderState(LightingEnable, saved.lighting);
    SetRenderState(FillMode, saved.fill);
    SetRenderState(CullMode, saved.cull);
    SetRenderState(DepthEnable, saved.depth);
    SetRenderState(AlphaBlendEnable, saved.blend);
    SetRenderState(YuvEnable, saved.yuv);
    SetStageState(0, AddressU, saved.addressU);
    SetStageState(0, AddressV, saved.addressV);
    SetStageState(0, ColorOp, saved.colorOp);
    SetStageState(0, ColorArg1, saved.colorArg);
}
