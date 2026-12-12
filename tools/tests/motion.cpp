// Drive the game motion code with predictable device transforms and bone samples.
#include "model_motion.h"
#include "render.h"
#include "screen.h"
#include "view.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

Matrix4 identity;
ApiMatrix modelViewTransform;
unsigned displayFlags;
static Matrix4 projection;
static int evaluations, externalEvaluations, floorTests, adjustments;

static void initView()
{
    for (int i = 0; i < 4; ++i)
        identity.elements[i][i] = 1;
    projection = identity;
}

ApiVector3::ApiVector3() {}
ApiVector3::ApiVector3(float a, float b, float c) : x(a), y(b), z(c) {}
ApiVector4::ApiVector4() {}
ApiMatrix::ApiMatrix() {}

int GetTransform(TransformSlot slot, Matrix4 *out)
{
    assert(slot == ViewSlot || slot == ProjectionSlot);
    *out = slot == ViewSlot ? identity : projection;
    return 0;
}

ApiMatrix *apiMultiply(ApiMatrix *out, const ApiMatrix *a, const ApiMatrix *b)
{
    Matrix4 temp = {};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            for (int i = 0; i < 4; ++i)
                temp.elements[r][c] += a->elements[r][i] * b->elements[i][c];
    static_cast<Matrix4 &>(*out) = temp;
    return out;
}

ApiMatrix &ApiMatrix::operator*=(const ApiMatrix &rhs)
{
    return *apiMultiply(this, this, &rhs);
}

ApiMatrix ApiMatrix::operator*(const ApiMatrix &rhs) const
{
    ApiMatrix result;
    return *apiMultiply(&result, this, &rhs);
}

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

ApiVector4 *apiTransform4(ApiVector4 *out, const ApiVector4 *in, const Matrix4 *matrix)
{
    const float source[] = {in->x, in->y, in->z, in->w};
    float dest[4] = {};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            dest[c] += source[r] * matrix->elements[r][c];
    *static_cast<Vec4 *>(out) = {dest[0], dest[1], dest[2], dest[3]};
    return out;
}

ApiVector3 *apiTransformCoord(ApiVector3 *out, const ApiVector3 *in, const Matrix4 *matrix)
{
    ApiVector4 point;
    static_cast<Vec4 &>(point) = {in->x, in->y, in->z, 1};
    apiTransform4(&point, &point, matrix);
    *out = ApiVector3(point.x / point.w, point.y / point.w, point.z / point.w);
    return out;
}

float modelFloorHeight(const Vec4 *, float offset)
{
    assert(offset == 10);
    ++floorTests;
    return 15;
}

void adjustSpecialPose(ModelLighting *) { ++adjustments; }
void adjustModel54Pose(ModelLighting *) { adjustments += 10; }

void Model::evaluateBone(int i)
{
    assert(!bones[i].evaluated);
    bones[i].evaluated = 1;
    ++evaluations;
}

void Model::evaluateExternalBone(int i)
{
    assert(!bones[i].evaluated);
    bones[i].evaluated = 1;
    ++externalEvaluations;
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
    unsigned bank[] = {0x74544c4d, 1, 12, 0x76544d4b, 31 | (7 << 16), 0x76544d4b, 0};
    Model mesh = {};
    mesh.boneCount = 31;
    mesh.baseSpeed = 0.5f;
    static_cast<Matrix4 &>(mesh.world) = identity;
    for (int i = 0; i < 31; ++i) {
        mesh.bones[i].transform = identity;
        mesh.bones[i].transform.rows[3] = {(float)i, (float)i * 2, 3, 1};
    }
    ModelLighting model = {};
    JointPose joints[34] = {};
    model.instance = &mesh;
    model.joints = joints;
    model.jointCount = 31;
    model.position = {20, 40, 60, 1};
    model.format = NewModel;
    model.motionFlags = HoldFinalFrame;
    modelResources[92].animations = (unsigned char *)bank;
    gameMode = InMission;
    initModelAnimation(&model, 92, 2);
    assert(model.motion == (unsigned char *)&bank[3] && model.motionData == (unsigned char *)&bank[7]);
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
    gameMode = TitleScreen;
    model.renderFlags = 0x800;
    advanceModelAnimation(&model);
    assert(mesh.specialPose && adjustments == 1 && mesh.floorHeight == -100000);
    model.modelId = 54;
    advanceModelAnimation(&model);
    assert(adjustments == 11);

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
    initExternalMotion(&model, (unsigned char *)bank, 2);
    assert(mesh.externalBank && mesh.externalMotion == (MotionHeader *)&bank[3]);
    assert(externalEvaluations == 31 && mesh.frameCount == 7);
    initModelAnimation(&model, 92, 2);
    assert(!mesh.externalBank && mesh.animation == modelResources[92].animations);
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
    }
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
    checkBounds();
    checkSkeleton();
    checkPlayback();
}
