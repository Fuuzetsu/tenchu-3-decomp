#include "camera_control.h"
#include "linkage.h"
#include "terrain.h"

struct PitchProfile {
    float height, minimumDistance, reach, maxPitch;
};

DATA_SECTION PitchProfile cameraPitchProfiles[3] = {
    {90.0f, 80.0f, 110.0f, 0.87266463f},
    {90.0f, 80.0f, 110.0f, 1.04719758f},
    {90.0f, 80.0f, 110.0f, 0.52359879f},
};

#define PROFILE cameraPitchProfiles[profile]

float pitchForTerrain(CameraController *control, Vec4 *eye, const Vec4 *target, int profile)
{
    struct {
        Vec4 normal, vertical, origin;
        float distance, level;
        Vec4 sample;
        CollisionResult hit;
        int unused;
        Vec4 clipped;
        float pitch;
    } s;
    copyVector(&s.sample, &control->subject);
    s.sample.x += sine(control->currentHeading) * -PROFILE.reach;
    s.sample.z += cosine(control->currentHeading) * -PROFILE.reach;
    s.sample.w = 1.0f;
    if (profile == 0 || profile == 2) {
        s.sample.y -= PROFILE.height;
        copyVector(&s.origin, &control->subject);
        s.origin.y -= PROFILE.height;
        if (clipCameraLine(control, &s.origin, &s.sample, &s.clipped, &s.normal)) {
            s.distance = distanceXZ(&s.origin, &s.clipped);
            if (s.distance < PROFILE.minimumDistance)
                return 0.0f;
            s.clipped.x += sine(control->currentHeading) * 3.0f;
            s.clipped.z += cosine(control->currentHeading) * 3.0f;
            copyVector(&s.sample, &s.clipped);
        } else {
            s.distance = PROFILE.reach;
        }

        // Sample the height field behind the subject, then check for a
        // nearer surface over the same vertical span.
        s.sample.y = control->subject.y - s.distance;
        s.level = terrainHeight(&s.sample);
        copyVector(&control->position, &s.sample);
        s.vertical.x = s.vertical.z = 0.0f;
        s.vertical.y = s.distance * 2.0f;
        s.vertical.w = 1.0f;
        if (traceBody(control, &s.vertical, &s.hit, 0xffffff, 0x2050)) {
            if (s.level > s.hit.point.y)
                s.level = s.hit.point.y;
        }
    } else {
        s.distance = PROFILE.reach;
        s.level = s.distance * 2.0f;
    }
    s.level -= control->subject.y;
    if (s.level < -s.distance)
        s.level = -s.distance;
    else if (s.level > s.distance)
        s.level = s.distance;
    s.pitch = PROFILE.maxPitch * (s.level / s.distance);
    if (control->viewType == 3 && s.pitch < 0.0f)
        s.pitch = 0.0f;
    pitchCameraEye(eye, target, s.pitch);
    return s.pitch;
}
