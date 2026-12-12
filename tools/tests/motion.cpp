// Drive the game motion code with predictable device transforms and bone samples.
#include "actor_events.h"
#include "actor_animation.h"
#include "model_motion.h"
#include "test_view.h"
#include "settings.h"
#include "render.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

short currentStage;
unsigned displayFlags;
static int evaluations, floorTests, wallTests, floorResponse = 2, cuts, dust, roll;
static bool hitWall;
unsigned short regionalEffectMode;

ApiMatrix *apiRotateX(ApiMatrix *out, float angle)
{
    applyRotationX(out, &identity, angle);
    return out;
}

ApiMatrix *apiRotateY(ApiMatrix *out, float angle)
{
    applyRotationY(out, &identity, angle);
    return out;
}

ApiVector3 *apiNormalize3(ApiVector3 *out, const ApiVector3 *in)
{
    float n = std::sqrt(in->x * in->x + in->y * in->y + in->z * in->z);
    assert(n != 0);
    *out = ApiVector3(in->x / n, in->y / n, in->z / n);
    return out;
}

int traceStageLine(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    assert(!flags);
    if (mask == 0x40000) {
        ++wallTests;
        assert(body->category == 10031 && body->shape == 2 && body->radius == 30);
        assert(std::abs(length(delta) - 10) < 0.0001f);
        hit->count = hitWall;
        hit->face.normal = {1, 0, 0, 0};
        return hitWall;
    }
    assert(mask == 0x20000 && !body->height && !body->segmentRadius && !body->radius);
    assert(std::abs(body->position.y + delta->y) < 0.0001f);
    ++floorTests;
    hit->count = floorResponse == 2;
    hit->point.y = 15;
    return floorResponse != 0;
}

float terrainHeight(const Vec4 *) { return -12; }
float sine(float angle) { return std::sin(angle); }
float cosine(float angle) { return std::cos(angle); }
float randomUnit() { return 0.5f; }
int randomBelow(int bound) { assert(bound == 100); return roll; }
void createGroundDust2(Vec4 *) { ++dust; }
void createCutEffect(Actor *actor, ModelLighting *model, unsigned short joint, const Vec4 *dir, short flags)
{
    assert(!actor && model == cutRequest.model && joint == 10 && flags == 1);
    assert(dir->z == 1 && dir->w == 0);
    ++cuts;
}

static void checkFloor()
{
    Vec4 p = {0, -20, 0, 1};
    floorResponse = 0;
    assert(modelFloorHeight(&p, 10) == -12);
    p.y = -10;
    assert(modelFloorHeight(&p, 10) == 10);
    floorResponse = 1;
    assert(modelFloorHeight(&p, 10) == 0);
    floorResponse = 2;
    floorTests = 0;
}

// The synthetic skeleton has identity rotations throughout. Verify what
// reaches the device and let the game position and combine the bones.
ApiQuaternion::ApiQuaternion() {}

ApiQuaternion *apiIdentityRotation(ApiQuaternion *out)
{
    out->x = out->y = out->z = 0;
    out->w = 1;
    return out;
}

static void checkIdentity(const ApiQuaternion *q)
{
    assert(q->x == 0 && q->y == 0 && q->z == 0 && std::fabs(q->w - 1.0f) < 0.00001f);
}

ApiQuaternion *apiSlerp(ApiQuaternion *out, const ApiQuaternion *a, const ApiQuaternion *b, float t)
{
    assert(t >= 0 && t <= 1);
    checkIdentity(a);
    checkIdentity(b);
    return apiIdentityRotation(out);
}

ApiQuaternion *apiMultiplyRotation(ApiQuaternion *out, const ApiQuaternion *a, const ApiQuaternion *b)
{
    checkIdentity(a);
    checkIdentity(b);
    return apiIdentityRotation(out);
}

ApiMatrix *apiRotationMatrix(ApiMatrix *out, const ApiQuaternion *rotation)
{
    checkIdentity(rotation);
    ++evaluations;
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}

ApiVector3 *apiInterpolate3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b, float t)
{
    assert(t >= 0 && t <= 1);
    *out = ApiVector3(a->x + t * (b->x - a->x), a->y + t * (b->y - a->y), a->z + t * (b->z - a->z));
    return out;
}

ApiMatrix *apiRotateZ(ApiMatrix *out, float angle)
{
    applyRotationZ(out, &identity, angle);
    return out;
}

ApiQuaternion *apiRotationFromMatrix(ApiQuaternion *out, const ApiMatrix *matrix)
{
    Matrix4 x, xy, expected;
    applyRotationX(&x, &identity, 0.25f);
    applyRotationY(&xy, &x, 0.5f);
    applyRotationZ(&expected, &xy, 1.0f);
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            assert(std::fabs(matrix->elements[i][j] - expected.elements[i][j]) < 1e-5f);
    return apiIdentityRotation(out);
}

static void checkStageBounds()
{
    for (short stage : {0, 6, 30}) {
        currentStage = stage;
        float limit = stage == 30 ? 5000 : stage == 6 ? 8000 : 12000;
        projection.elements[3][3] = limit;
        assert(!stageBoundsOutsideView({0, 0, 1}, {1, 1, 2}));
        projection.elements[3][3] = limit + 1;
        assert(stageBoundsOutsideView({0, 0, 1}, {1, 1, 2}));
    }
    projection.elements[3][3] = -100;
    assert(stageBoundsOutsideView({0, 0, 1}, {1, 1, 2}));
    currentStage = 26;
    assert(!stageBoundsOutsideView({0, 0, 1}, {1, 1, 2}));
    currentStage = 0;
    gameMode = 6;
    assert(!stageBoundsOutsideView({0, 0, 1}, {1, 1, 2}));
    gameMode = 0;
    projection = identity;
    assert(stageBoundsOutsideView({-300, 200, 0}, {-250, 201, 1}));
}

static void checkBounds()
{
    projection.elements[3][3] = 200;
    assert(!boundsOutsideView({-400, -400, 0}, {400, 400, 0}));
    assert(!boundsOutsideView({200, 200, 0}, {300, 300, 0}));
    assert(boundsOutsideView({201, 0, 0}, {301, 0, 0}));
    assert(boundsOutsideView({-301, 0, 0}, {-201, 0, 0}));
    assert(boundsOutsideView({0, 201, 0}, {0, 301, 0}));
    assert(boundsOutsideView({0, -301, 0}, {0, -201, 0}));
    projection.elements[3][3] = 5001;
    assert(boundsOutsideView({0, 0, 0}, {1, 1, 1}));
    projection.elements[3][3] = -200;
    assert(boundsOutsideView({0, 0, 0}, {1, 1, 1}));
    projection = identity;
    assert(!boundsOutsideView({-300, 200, 0}, {-250, 201, 1}));
    assert(boundsOutsideView({-300, 200, 0}, {-250, 200, 1}));
}

static void checkSkeleton()
{
    BoneDescription bones[103] = {};
    std::strcpy(bones[0].name, "root");
    for (int i = 1; i < 8; ++i)
        std::sprintf(bones[i].name, "EX-%02d", i - 1);
    for (int i = 8; i < 31; ++i)
        std::sprintf(bones[i].name, "%02d-jnt", i - 8);
    mapModelJoints(bones);
    for (int i = 0; i < 31; ++i)
        assert(boneToJoint[i] == i && jointToBone[i] == i);
    assert(boneToJoint[31] == -1 && jointToBone[31] == 0);
    std::strcpy(bones[102].name, "EX-03");
    mapModelJoints(bones);
    assert(jointToBone[4] == 4);
    jointMapReady = 0;
    mapModelJoints(bones);
    assert(jointToBone[4] == 102);
    bones[102].name[0] = 0;
    jointMapReady = 0;
    mapModelJoints(bones);
}

static void checkPlayback()
{
    // One short motion. The first two words are the tag and count.
    struct TestBank {
        unsigned tag, count, first;
        MotionTracks clip;
        MotionTrack tracks[31];
    } bank = {};
    bank.tag = 0x74544c4d;
    bank.count = 1;
    bank.first = 12;
    bank.clip.tag = 0x76544d4b;
    bank.clip.jointCount = 31;
    bank.clip.frames = 7;
    Model mesh = {};
    BoneDescription skeleton[31] = {};
    mesh.boneCount = 31;
    mesh.skeleton = skeleton;
    mesh.baseSpeed = 0.5f;
    static_cast<Matrix4 &>(mesh.world) = identity;
    for (int i = 0; i < 31; ++i) {
        ModelBone &bone = mesh.bones[i];
        static_cast<Matrix4 &>(bone.transform) = identity;
        bone.transform.rows[3] = {(float)i, (float)i * 2, 3, 1};
        bone.adjustment.w = 30000;
        bone.blend = 1;
        ApiVector3 position((float)i, (float)i * 2, 3);
        skeleton[i].bind.rows[3] = {position.x, position.y, position.z, 1};
        skeleton[i].joint = i;
        skeleton[i].parent = -1;
        skeleton[i].paletteIndex = -1;
        MotionTrack &track = bank.tracks[i];
        bank.clip.offsets[i] = (unsigned char *)&track - (unsigned char *)&bank;
        packPosition(&track.position, &position);
        ApiQuaternion q;
        packRotation(&track.rotation, apiIdentityRotation(&q));
    }
    mesh.rotateJoint(0.25f, 0.5f, 1.0f, 2);
    assert(mesh.bones[2].adjustment.w == 30000);
    skeleton[2].parent = 1;
    ModelBone attached[3];
    attached[1].transform = mesh.bones[1].transform;
    attachBonePosition(attached, skeleton, 2);
    auto &p = attached[2].transform.rows[3];
    assert(p.x == 3 && p.y == 6 && p.z == 6);
    skeleton[2].paletteIndex = 0;
    static_cast<Matrix4 &>(skeleton[2].inverseBind) = identity;
    ModelLighting model = {};
    JointPose joints[34] = {};
    model.instance = &mesh;
    model.joints = joints;
    model.jointCount = 31;
    model.position = {20, 40, 60, 1};
    model.format = NewModel;
    model.motionFlags = HoldFinalFrame;
    modelResources[92].animations = (unsigned char *)&bank;
    gameMode = InMission;
    initModelAnimation(&model, 92, 2);
    assert(model.motion == (unsigned char *)&bank.clip && model.motionData == model.motion + 16);
    assert(!evaluations && model.frame == 1 && mesh.frameCount == 7);
    assert(mesh.world.rows[3].y == -40 && mesh.floorHeight == -15);
    assert(!mesh.newMotion && !mesh.motionIndex && mesh.bankId == 92);
    assert(joints[31].world.rows[3].x == 30 && joints[32].world.rows[3].x == 31);
    assert(model.localMin.x == 1 && model.localMax.x == 30);
    assert(model.localMin.y == -60 && model.localMax.y == -2);
    assert(model.origin.x == 21 && model.origin.y == 38 && model.origin.z == 63);
    for (int i = 2; i <= 6; ++i) {
        assert(!advanceModelAnimation(&model));
        assert(model.frame == i && evaluations == (i - 1) * 31);
    }
    assert(advanceModelAnimation(&model) && model.frame == 6 && mesh.ended && !mesh.loops());
    assert(advanceModelAnimation(&model) && (model.motionFlags & ReachedLastFrame));
    assert(floorTests == 8);
    assert(mesh.rootPosition.y == 2 && mesh.palette[0].rows[3].x == 3);
    assert(mesh.bones[2].transform.rows[3].y == 6 && joints[2].world.rows[3].y == 34);

    model.motionFlags = 0;
    gameFlags = Timing50Hz;
    assert(!advanceModelAnimation(&model) && model.frame == 1 && !mesh.ended);
    assert(mesh.speed == 0.6f);
    for (int i = 0; i < 4; ++i)
        assert(!advanceModelAnimation(&model));
    assert(model.frame == 6);
    assert(advanceModelAnimation(&model) && model.frame == 0);
    gameFlags = 0;
    model.slowFrames = 2;
    advanceModelAnimation(&model);
    assert(mesh.speed == 0.15f && model.slowFrames == 1);
    advanceModelAnimation(&model);
    assert(mesh.speed == 0.2f && !model.slowFrames);
    advanceModelAnimation(&model);
    assert(mesh.speed == 0.5f);

    model.motionFlags = DisableTranslation | SkipJointOneBlend;
    assert(!blendModelAnimation(&model, 92, 2, 4));
    assert(mesh.blending && mesh.blendFrames == 4 && mesh.previousBank == mesh.animation);
    assert(joints[0].weight == 0 && joints[0].step == 0.25f);
    assert(joints[1].weight == 1 && joints[1].step == 0);
    assert(!mesh.bones[1].translation && mesh.bones[0].blend);
    for (int i = 0; i < 3; ++i)
        assert(!updateModelBlend(&model));
    assert(updateModelBlend(&model) && model.motionFlags == BlendComplete);
    assert(!mesh.blending && mesh.time == 0);
    for (int i = 8; i <= 30; ++i) {
        skeleton[i].paletteIndex = i - 7;
        static_cast<Matrix4 &>(skeleton[i].inverseBind) = identity;
    }
    model.modelId = 35;
    breakModelApart(&model);
    assert(!model.renderFlags);
    model.modelId = 1;
    regionalEffectMode = 1;
    roll = 39;
    breakModelApart(&model);
    assert(!model.renderFlags);
    roll = 40;
    breakModelApart(&model);
    assert(cuts == 1 && (model.renderFlags & 0x800));
    JointPose &part = joints[11];
    assert(part.velocity.y == -8 && part.velocity.z == -2);
    gameMode = TitleScreen;
    hitWall = true;
    advanceModelAnimation(&model);
    assert(mesh.specialPose && wallTests == 1 && mesh.floorHeight == -100000);
    assert(part.position.y == 10 && part.world.rows[3].y == 10);
    assert(std::abs(part.velocity.x - 1.8f) < 0.0001f && !part.velocity.z);
    assert(mesh.palette[4].rows[3].y == 30);
    part.position.y = 14;
    part.velocity.y = 2;
    hitWall = false;
    adjustSpecialPose(&model);
    assert(part.position.y == 15 && part.velocity.y < 0 && (part.flags & JointBounced) && dust == 1);
    part.velocity.y = 1;
    adjustSpecialPose(&model);
    assert(part.flags & JointStopped);
    int tests = wallTests;
    adjustSpecialPose(&model);
    assert(wallTests == tests && dust == 2);

    regionalEffectMode = 4;
    model.modelId = 54;
    part.flags &= ~JointStopped;
    breakModelApart(&model);
    assert(model.viewDetail[0] == 0x83 && !(part.flags & JointBounced));
    assert(joints[8].velocity.y == -6);
    advanceModelAnimation(&model);
    assert(wallTests == tests + 23 && (part.flags & JointStopped));
    assert((joints[9].flags & JointStopped) && !(joints[10].flags & JointStopped));
    assert(joints[8].position.y == 5 && joints[12].position.y == 5 && dust == 4);
    regionalEffectMode = 0;

    // Outside the sole viewport playback continues without refreshing the bones.
    projection.elements[3][3] = 5001;
    int before = evaluations;
    advanceModelAnimation(&model);
    assert(evaluations == before);
    gameFlags = SplitScreen;
    advanceModelAnimation(&model);
    assert(evaluations == before + 31);
    projection = identity;
    gameFlags = 0;
    model.renderFlags = 0;
    struct ExternalBank {
        unsigned tag, count, first;
        MotionHeader clip;
        MotionKey keys[4][30];
    } external = {};
    external.count = 1;
    external.first = 12;
    external.clip = bank.clip;
    for (int i = 0; i < 4; ++i) {
        for (MotionKey &key : external.keys[i])
            key.w = -4096;
        external.keys[i][1].y = (short)((i + 1) * 32);
    }
    before = evaluations;
    setModelBank(&mesh, 92);
    initExternalMotion(&model, (unsigned char *)&external, 2);
    assert(mesh.externalBank && mesh.externalMotion == &external.clip);
    assert(evaluations == before + 31 && mesh.frameCount == 7);
    assert(mesh.rootPosition.y == -1);
    advanceModelAnimation(&model);
    assert(mesh.rootPosition.y == -1.5f);
    initModelAnimation(&model, 92, 2);
    assert(!mesh.externalBank && mesh.animation == modelResources[92].animations);
    initMotionAtOffset(&model, (unsigned char *)&external.clip, 0);
    assert(model.motion == (unsigned char *)&external.clip && mesh.externalBank);
    assert(mesh.animation == (unsigned char *)&external.clip && mesh.motionIndex == 0);
    initMotionAtOffset(&model, nullptr, ~0u);
    assert(model.motionFlags & NoMotion);
    model.base = &external;
    initBaseMotion(&model, external.first);
    assert(!(model.motionFlags & NoMotion) && model.motionData == model.motion + 16);
    initBaseMotion(&model, 0);
    assert(model.motionFlags & NoMotion);
    assert(model.worldMin.y == model.localMin.y + model.position.y);
    joints[0].world.rows[3].x = 0;
    resetJointWorld(&model);
    assert(joints[0].world.rows[3].x == 20);
    initModelAnimation(&model, 92, 1);
    assert(model.motionFlags & NoMotion);
    assert(joints[1].world.rows[3].x == 20);
    initModelAnimation(&model, 92, 4);
    assert(model.motionFlags & NoMotion);

    Matrix4 parent;
    attachmentMatrix(&parent, &model, 34, 0);
    assert(!parent.rows[3].x);
    displayFlags = 0x10000;
    attachmentMatrix(&parent, &model, 34, 0);
    assert(parent.rows[3].x == 20);
    displayFlags = 0;
    attachmentMatrix(&parent, &model, 1, 1);
    assert(parent.rows[3].x == 20);
    attachmentMatrix(&parent, &model, 2, 0);
    assert(parent.rows[0].z == -1 && parent.rows[1].y == -1 && parent.rows[3].x == 20);
}

static void readBank(unsigned size)
{
    // check_disc.py validates every offset and header before invoking this path.
    std::vector<unsigned char> bank(size);
    assert(std::fread(bank.data(), 1, size, stdin) == size);
    Model mesh = {};
    modelResources[92].animations = bank.data();
    setModelBank(&mesh, 92);
    for (int i = 0; i < motionCount(bank.data()); ++i) {
        mesh.selectMotion(i + 2);
        assert(mesh.motionIndex == i);
        const MotionHeader *header = motionHeader(bank.data(), mesh.motionIndex);
        assert(header->jointCount == 31 && header->tag == 0x76544d4b);
        short frames = motionFrames(bank.data(), i);
        assert(std::fwrite(&frames, sizeof(frames), 1, stdout) == 1);
        for (int joint = 0; joint < header->jointCount; ++joint) {
            const MotionKey *p = positionKeys(bank.data(), i, joint);
            const MotionKey *r = rotationKeys(bank.data(), i, joint);
            unsigned samples = (frames + 1) / 2;
            unsigned positions = hasPositionKeys(bank.data(), i, joint) ? samples : 1;
            unsigned rotations = hasRotationKeys(bank.data(), i, joint) ? samples : 1;
            unsigned layout[] = {
                (unsigned)((const unsigned char *)p - bank.data()),
                (unsigned)((const unsigned char *)r - bank.data()),
                positions, rotations
            };
            assert(std::fwrite(layout, sizeof(layout), 1, stdout) == 1);
            for (unsigned k = 0; k < positions; ++k) {
                ApiVector3 position;
                MotionKey copy = {};
                unpackPosition(&position, &p[k]);
                if (joint == 1) {
                    Vec4 sampled = {};
                    int frame = 2*k;
                    assert(actorMotionPosition(&sampled, 92, nullptr, i + 2, frame));
                    assert(sampled.x == position.x && sampled.y == -position.y &&
                           sampled.z == position.z && sampled.w == 1);
                    Vec4 odd = {};
                    sampleMotionPosition(&odd, 92, i + 2, frame + 1);
                    assert(!std::memcmp(&sampled, &odd, sizeof(odd)));
                    sampleMotionPosition(&sampled, 92, i + 2, frames + 1);
                    assert(!std::memcmp(&sampled, &odd, sizeof(odd)));
                }
                packPosition(&copy, &position);
                assert(copy.x == p[k].x && copy.y == p[k].y && copy.z == p[k].z);
            }
            for (unsigned k = 0; k < rotations; ++k) {
                ApiQuaternion q;
                unpackRotation(&q, &r[k]);
                float norm = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
                assert(std::fabs(norm - 1.0f) < 0.001f);
            }
        }
    }
}

static void checkPoseFit()
{
    Model mesh, donor;
    ModelGroup group = {};
    BoneDescription base[4], alternate[4];
    JointPose joints[33] = {}, saved[33] = {};
    ModelLighting model = {};
    model.modelId = 7;
    model.instance = &mesh;
    model.joints = joints;
    model.jointCount = 31;
    mesh.skeleton = base;
    mesh.boneCount = 4;
    mesh.paletteCount = 1;
    donor.skeleton = alternate;
    modelResources[5].model = &donor;
    modelResources[5].flags = ModelReady;
    for (int i = 0; i < 4; ++i) {
        jointToBone[i] = i;
        base[i].joint = i;
        base[i].parent = i <= 1 ? -1 : 1;
        static_cast<Matrix4 &>(base[i].bind) = identity;
        base[i].bind.rows[3].y = i + 1;
        alternate[i] = base[i];
        alternate[i].bind.rows[3].y = 10 - i;
    }
    auto test = [&](int id, float target) {
        for (int i = 0; i < 4; ++i) {
            static_cast<Matrix4 &>(mesh.bones[i].transform) = identity;
            mesh.bones[i].transform.rows[3].y = float(i);
        }
        static_cast<Matrix4 &>(mesh.palette[0]) = identity;
        for (int i = 0; i < 33; ++i) {
            joints[i].current = identity;
            joints[i].flags = saved[i].flags = WorldReady | JointBounced;
        }
        assert(fitAnimationPose(saved, &model, id) == 0 && model.modelId == 7);
        float distance = target - 2;
        assert(std::abs(mesh.bones[2].transform.rows[3].y - target) < 0.001f);
        assert(std::abs(mesh.palette[0].rows[3].y - distance) < 0.001f);
        for (int i = 0; i < 33; ++i) {
            assert(std::abs(joints[i].current.rows[3].y + distance) < 0.001f);
            assert(saved[i].flags == (id == 7 ? WorldReady | JointBounced : JointBounced));
        }
    };
    test(7, 2); // Same model leaves the pose alone.
    test(5, 5); // No mesh groups. Fall back to local offsets.
    donor.groups = &group;
    test(5, 18);
    test(2, 1 + 115.005f + 8.352f);
    test(32, 1 + 103.017f + 9.271f);
    modelResources[5] = {};
}

int main(int argc, char **argv)
{
    initView();
    resetModelResources();
    if (argc == 2) {
        unsigned size;
        assert(std::sscanf(argv[1], "%u", &size) == 1);
        readBank(size);
        return 0;
    }
    checkStageBounds();
    checkBounds();
    checkFloor();
    checkSkeleton();
    checkPlayback();
    checkPoseFit();
}
