#include "actor_animation.h"
#include "linkage.h"
#include "model_motion.h"

extern "C" void *memcpy(void *out, const void *source, unsigned size);

DATA_SECTION JointOffset pl00Offsets[31] = {
    {0.0f, -115.005f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {3.134f, -8.352f, 1.76f},
    {3.133f, -8.499f, -0.792f},
    {13.34f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {13.34f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {-2.186e-13f, 0.0f, 0.0f},
    {14.821f, -0.007f, 0.0f},
    {17.834f, -0.019f, 0.0f},
    {12.688f, 0.0f, 0.0f},
    {17.846f, 0.0f, -2.967e-11f},
    {16.406f, 0.0f, 0.0f},
    {26.184f, 0.0f, 0.0f},
    {23.241f, 0.002f, 0.0f},
    {17.846f, 0.0f, -8.341e-13f},
    {16.484f, 0.0f, 0.0f},
    {26.205f, 0.0f, 0.0f},
    {24.323f, -0.022f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {15.903f, 0.0f, 0.0f},
    {10.008f, 0.0f, 0.0f},
    {51.878f, 0.0f, 0.0f},
    {45.471f, 0.033f, 0.007f},
    {11.575f, 0.0f, 0.0f},
    {15.903f, 0.0f, 2.368e-13f},
    {10.036f, 0.0f, 0.0f},
    {51.878f, 0.0f, 0.0f},
    {45.505f, 0.037f, 0.01f},
    {11.575f, 0.0f, 4.911e-11f},
};

DATA_SECTION JointOffset em00Offsets[31] = {
    {0.0f, -103.017f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {7.495f, -9.271f, 2.025f},
    {7.541f, -9.442f, -0.946f},
    {8.212f, 0.123f, -1.65f},
    {0.0f, 0.0f, 0.0f},
    {8.17f, 0.0f, 1.643f},
    {0.0f, 0.0f, 0.0f},
    {-1.748e-13f, 0.0f, 0.0f},
    {18.231f, -0.007f, 0.0f},
    {23.2f, -0.019f, 0.0f},
    {11.106f, -0.01f, 0.0f},
    {23.34f, 0.051f, 0.066f},
    {16.376f, -0.095f, 0.046f},
    {28.137f, 0.0f, 0.0f},
    {23.713f, -0.07f, 0.0f},
    {23.34f, 0.051f, 0.002f},
    {16.514f, 0.012f, 0.0f},
    {27.59f, 0.0f, 0.0f},
    {24.187f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f},
    {14.037f, 0.0f, 0.0f},
    {1e+01f, 0.0f, 0.0f},
    {35.545f, 0.0f, 0.0f},
    {42.162f, 0.033f, 0.006f},
    {14.675f, 0.0f, 0.07f},
    {14.037f, 0.0f, -5.668e-13f},
    {1e+01f, 0.0f, 0.0f},
    {35.573f, 0.0f, 0.0f},
    {42.079f, 0.036f, 0.01f},
    {14.72f, 0.0f, 0.07f},
};

// The caller lends the shared sprite buffer as a second joint array.
// Only the saved world-valid flags are touched there.
float fitAnimationPose(JointPose *buffer, ModelLighting *model, int id)
{
    if (model->modelId == id)
        return 0.0f;
    JointPose *parts = model->joints;
    Model *donor = getModel(id);
    float jointCount;
    if (model->jointCount > 1)
        jointCount = 33.0f;
    else
        jointCount = (float)model->jointCount;

    // Reconstruct the reference height without replacing the live skeleton.
    ModelBone temporary[103];
    BoneDescription descriptions[103];
    {
        Model *current = model->instance;
        int n;
        float joint2Y, joint3Y, adjustY;
        if (donor) {
            if (!donor->groups)
                donor = 0;
            else
                memcpy(descriptions, donor->skeleton, current->boneCount * sizeof(BoneDescription));
        }
        if (!donor && current)
            memcpy(descriptions, current->skeleton, current->boneCount * sizeof(BoneDescription));

#define SET_BIND(table) \
    for (n = 0; n < current->boneCount; ++n) { \
        descriptions[n].bind.rows[3].x = table[descriptions[n].joint].x; \
        descriptions[n].bind.rows[3].y = 0.0f - table[descriptions[n].joint].y; \
        descriptions[n].bind.rows[3].z = table[descriptions[n].joint].z; \
    }
        if (id == 32) {
            SET_BIND(em00Offsets);
        }
        if (id == 2) {
            SET_BIND(pl00Offsets);
        }
#undef SET_BIND

        memcpy(temporary, current->bones, current->boneCount * sizeof(ModelBone));
        for (n = 0; n < current->boneCount; ++n) {
            if (descriptions[n].joint > 1) {
                attachBonePosition(temporary, descriptions, n);
            } else if (descriptions[n].joint == 1) {
                temporary[n].transform.rows[3].y -= temporary[n - 1].transform.rows[3].y;
                temporary[n].transform.rows[3].y += descriptions[n - 1].bind.rows[3].y;
            }
        }
        for (n = 0; n < current->boneCount; ++n) {
            if (descriptions[n].joint == 2)
                joint2Y = temporary[n].transform.rows[3].y;
            if (descriptions[n].joint == 3)
                joint3Y = temporary[n].transform.rows[3].y;
        }
        if (joint2Y > joint3Y)
            adjustY = joint3Y;
        else
            adjustY = joint2Y;
        {
            ApiVector4 first, second;
            current->bonePosition(&first, 2);
            current->bonePosition(&second, 3);
            if (first.y > second.y)
                adjustY -= second.y;
            else
                adjustY -= first.y;
        }
        current->shiftBones(adjustY);
        for (n = 0; n < jointCount; ++n) {
            parts[n].flags &= ~WorldReady;
            buffer[n].flags &= ~WorldReady;
            parts[n].current.rows[3].y -= adjustY;
        }
        updateJointBounds(model);
    }
    return 0.0f;
}
