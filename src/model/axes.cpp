#include "model_motion.h"
#include "model_render.h"
#include "render.h"

extern "C" int strncmp(const char *a, const char *b, unsigned n);

struct JointEndpoint {
    float x, y, z;
    unsigned color;
};

void Model::drawJointAxes()
{
    JointEndpoint line[2];
    saveModelStates(device);
    SetRenderState(DepthEnable, 0);
    SetRenderState(DepthWriteEnable, 0);
    SetRenderState(AlphaBlendEnable, 0);
    SetRenderState(SourceBlend, BlendOne);
    SetRenderState(DestinationBlend, BlendOne);
    SetRenderState(CullMode, CullCounterClockwise);
    SetRenderState(LightingEnable, 0);
    int index = 0;
    int parent = 0;
    SetTransform(WorldSlot, &world);
    for (index = 0; index < boneCount; ++index) {
        // A chain with no earlier joint uses bone zero as its endpoint.
        int parentJoint = 0;
        if (!strncmp(skeleton[index].name + 2, "-jnt", 4)) {
            parent = index;
            while (skeleton[parent].parent >= 0) {
                parent = skeleton[parent].parent;
                if (!strncmp(skeleton[parent].name + 2, "-jnt", 4)) {
                    parentJoint = parent;
                    break;
                }
            }
            modelViewTransform = bones[index].transform;
            line[0].x = modelViewTransform.rows[3].x;
            line[0].y = modelViewTransform.rows[3].y;
            line[0].z = modelViewTransform.rows[3].z;
            if (parentJoint >= 0) {
                modelViewTransform = bones[parentJoint].transform;
                line[1].x = modelViewTransform.rows[3].x;
                line[1].y = modelViewTransform.rows[3].y;
                line[1].z = modelViewTransform.rows[3].z;
            } else {
                line[1].x = line[0].x;
                line[1].y = line[0].y;
                line[1].z = line[0].z;
            }
            line[0].color = 0xffff0000;
            line[1].color = 0xff00ff00;
            SetVertexShader(WorldColorFormat);
            SetPixelShader(0);
            SetTexture(0, 0);
            DrawPrimitiveUP(LineList, 2, line, sizeof(JointEndpoint));

            modelViewTransform = bones[index].transform;
#define AXIS(row, tint) \
            line[0].color = tint; \
            line[1].color = tint; \
            line[1].x = modelViewTransform.rows[row].x * 5.0f + line[0].x; \
            line[1].y = modelViewTransform.rows[row].y * 5.0f + line[0].y; \
            line[1].z = modelViewTransform.rows[row].z * 5.0f + line[0].z; \
            DrawPrimitiveUP(LineList, 2, line, sizeof(JointEndpoint))
            AXIS(0, 0xff00ffff);
            AXIS(1, 0xffff00ff);
            AXIS(2, 0xffffff00);
#undef AXIS
        }
    }
    restoreModelStates(device);
}
