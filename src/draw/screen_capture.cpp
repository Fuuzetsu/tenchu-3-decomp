#include "screen_capture.h"
#include "draw_queue.h"
#include "linkage.h"
#include "skill_demo.h"

DATA_SECTION Texture *captureTexture = 0;
DATA_SECTION Texture *historyTexture = 0;
DATA_SECTION Surface *captureSurface = 0;
DATA_SECTION Surface *historySurface = 0;
DATA_SECTION Surface *backBuffer = 0;
DATA_SECTION Surface *depthSurface = 0;
DATA_SECTION int blendHistory = 0;
DATA_SECTION int pendingScale = 0;
DATA_SECTION float captureWidth = 0;
DATA_SECTION float captureHeight = 0;
DATA_SECTION unsigned char historyAlpha = 0;

extern int overlayFrame;
extern int overlayActive;

#define DROP(resource) releaseGraphicsResource(resource); resource = 0

void initScreenCapture()
{
    blendHistory = 0;
    pendingScale = 0;
    if (!CreateTexture(1280, 480, 1, 0, LinearARGB, 0, &captureTexture)) {
        if (!GetSurfaceLevel(captureTexture, 0, &captureSurface)) {
            if (!CreateTexture(640, 480, 1, 0, LinearARGB, 0, &historyTexture)) {
                if (!GetSurfaceLevel(historyTexture, 0, &historySurface)) {
                    if (!GetDepthStencilSurface(&depthSurface)) {
                        if (!GetBackBuffer(0, 0, &backBuffer)) {
                            historyAlpha = 128;
                            captureWidth = 1280.0f;
                            captureHeight = 480.0f;
                        } else {
                            backBuffer = 0;
                            DROP(depthSurface);
                            DROP(historySurface);
                            DROP(historyTexture);
                            DROP(captureSurface);
                            DROP(captureTexture);
                        }
                    } else {
                        backBuffer = 0;
                        depthSurface = 0;
                        DROP(historySurface);
                        DROP(historyTexture);
                        DROP(captureSurface);
                        DROP(captureTexture);
                    }
                } else {
                    backBuffer = 0;
                    depthSurface = 0;
                    historySurface = 0;
                    DROP(historyTexture);
                    DROP(captureSurface);
                    DROP(captureTexture);
                }
            } else {
                backBuffer = 0;
                depthSurface = 0;
                historySurface = 0;
                historyTexture = 0;
                DROP(captureSurface);
                DROP(captureTexture);
            }
        } else {
            backBuffer = 0;
            depthSurface = 0;
            historySurface = 0;
            historyTexture = 0;
            captureSurface = 0;
            DROP(captureTexture);
        }
    } else {
        backBuffer = 0;
        depthSurface = 0;
        historySurface = 0;
        historyTexture = 0;
        captureSurface = 0;
        captureTexture = 0;
    }
}

void captureScreen()
{
    if ((demoFlags & 1) | (overlayFrame > 0 && overlayActive))
        return;
    if (captureTexture)
        CopyRects(backBuffer, 0, 0, captureSurface, 0);
}

void setCaptureSize(float width, float height)
{
    pendingScale = 1;
    captureWidth = width;
    captureHeight = height;
}

void applyBufferScale()
{
    if (pendingScale) {
        float width = captureWidth / 1280.0f;
        float height = captureHeight / 480.0f;
        SetBufferScale(width, height);
        pendingScale = 0;
    }
}

void bindScreenCapture()
{
    if (captureTexture)
        SetTexture(0, captureTexture);
    else
        SetTexture(0, 0);
}

void enableHistory(unsigned char alpha)
{
    if (historyTexture) {
        if (!blendHistory) {
            blendHistory = 1;
            historyAlpha = alpha;
            SetRenderTarget(historySurface, 0);
            Clear(0, 0, ClearColor, 0, 1.0f, 0);
            SetRenderTarget(backBuffer, depthSurface);
        } else {
            historyAlpha = alpha;
        }
    }
}

void disableHistory()
{
    if (historyTexture)
        blendHistory = 0;
}

void drawHistory()
{
    TextureVertex v[4];
    if (historyTexture && blendHistory) {
        SetStageState(0, AddressU, Clamp);
        SetStageState(0, AddressV, Clamp);
        SetRenderTarget(historySurface, 0);
        SetRenderState(LightingEnable, 0);
        SetRenderState(CullMode, CullCounterClockwise);
        SetRenderState(DepthEnable, 0);
        SetRenderState(DepthWriteEnable, 0);
        v[0].x = v[2].x = 0.0f;
        v[1].x = v[3].x = 640.0f;
        v[0].y = v[1].y = 0.0f;
        v[2].y = v[3].y = 480.0f;
        v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
        v[0].u = v[2].u = 0.0f;
        v[1].u = v[3].u = captureWidth;
        v[0].v = v[1].v = 0.0f;
        v[2].v = v[3].v = captureHeight;
        v[0].rhw = v[1].rhw = v[2].rhw = v[3].rhw = 1.0f;
        v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)historyAlpha << 24) | 0xffffff;
        SetTexture(0, captureTexture);
        SetVertexShader(TextureFormat);
        SetStageState(0, AlphaOp, SelectArg2);
        SetRenderState(AlphaBlendEnable, 1);
        SetRenderState(SourceBlend, SourceAlpha);
        SetRenderState(DestinationBlend, InverseSourceAlpha);
        DrawPrimitiveUP(TriangleStrip, 2, v, sizeof(TextureVertex));
        SetStageState(0, AlphaOp, Modulate2x);

        // Copy the accumulated frame back at the fixed display size.
        SetRenderTarget(backBuffer, depthSurface);
        v[1].u = v[3].u = 640.0f;
        v[2].v = v[3].v = 480.0f;
        SetTexture(0, historyTexture);
        SetRenderState(AlphaBlendEnable, 0);
        DrawPrimitiveUP(TriangleStrip, 2, v, sizeof(TextureVertex));
        SetTexture(0, 0);
        SetStageState(0, AddressU, Wrap);
        SetStageState(0, AddressV, Wrap);
    }
}
