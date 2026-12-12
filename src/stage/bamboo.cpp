#include "bamboo.h"
#include "actor_events.h"
#include "body_list.h"
#include "model_draw.h"
#include "linkage.h"

DATA_SECTION int bambooCount = 0;
DATA_SECTION Bamboo bamboo[10] = {};
DATA_SECTION ModelLighting bambooModels[10][3];
DATA_SECTION int bambooFiles[10][3] = {
    {182, 183, 184}, {182, 183, 184}, {170, 171, 172}, {176, 177, 178}, {176, 177, 178},
    {188, 189, 190}, {188, 189, 190}, {194, 195, 196}, {200, 201, 202}, {200, 201, 202}
};
DATA_SECTION BambooPlacement bambooPlacements[10] = {
    {{0x163e0, 0x19170, 0x1a790}, {11984.5f, -1900, -13455.5f, 0}, 2},
    {{0x163e0, 0x19170, 0x1a790}, {11976, -1900, -13674.5f, 0}, 2},
    {{0, 0x3790, 0x5280}, {12092.5f, -1900, -13552, 0}, 0},
    {{0xc210, 0xefa0, 0x10600}, {12153, -1900, -13616, 0}, 1},
    {{0xc210, 0xefa0, 0x10600}, {12193, -1900, -13468, 0}, 1},
    {{0x20460, 0x231b0, 0x252a0}, {12948.5f, -1885, -12764.5f, 0}, 3},
    {{0x20460, 0x231b0, 0x252a0}, {13049, -1885, -12733.5f, 0}, 3},
    {{0x2abb0, 0x2e2b0, 0x307c0}, {12993.5f, -1886, -12654, 0}, 4},
    {{0x37770, 0x3a580, 0x3c9a0}, {12923.5f, -1885, -12534, 0}, 5},
    {{0x37770, 0x3a580, 0x3c9a0}, {13049, -1885, -12533, 0}, 5}
};

enum { FullStalk = 1, ShortStalk = 2, Stump = 3, DrawBamboo = 64 };

#define REGISTER_FORM(form)                                                          \
    initBody(&bamboo[i].form, &bamboo[i].position, &orientation,                     \
             (geometry->max.z - geometry->min.z) / 2.0f,                             \
             -(geometry->max.y - geometry->min.y), 20000);                           \
    registerSecondaryBody(&bamboo[i].form);                                          \
    bamboo[i].form.group = 16

void registerStage1Prop(CollisionGroup *geometry)
{
    Vec4 orientation;
    unsigned short i;
    setOrigin(&orientation);
    i = geometry->index & 0xff;
    if (bambooCount < i + 1)
        bambooCount = i + 1;
    bamboo[i].position.x = bambooPlacements[i].position.x;
    bamboo[i].position.y = bambooPlacements[i].position.y;
    bamboo[i].position.z = bambooPlacements[i].position.z;
    bamboo[i].position.w = 1.0f;
    bamboo[i].variety = bambooPlacements[i].variety;
    if (geometry->type == 0) {
        bamboo[i].state = FullStalk;
        bamboo[i].delay = 0;
        bamboo[i].full.geometry = geometry;
        REGISTER_FORM(full);
    } else if (geometry->type == 1) {
        bamboo[i].shortened.geometry = geometry;
        bamboo[i].shortened.geometry->flags |= GroupDisabled;
        REGISTER_FORM(shortened);
    } else {
        bamboo[i].stump.geometry = geometry;
        bamboo[i].stump.geometry->flags |= GroupDisabled;
        REGISTER_FORM(stump);
    }
    bamboo[i].flags = DrawBamboo;
}

#define DRAW_FORM(n)                                                               \
    bamboo[j].data = stageObjectData + bambooPlacements[j].offset[n];                \
    copyVector(&bambooModels[j][n].position, &bamboo[j].position);                  \
    advanceModelAnimation(&bambooModels[j][n]);                                     \
    updateModelBounds(&bambooModels[j][n]);                                         \
    drawModel(&bambooModels[j][n], 2)

void updateBamboo()
{
    Vec4 color;
    CollisionBody *stalk;
    int index;
    float height;
    CollisionGroup *object;
    int j;
    color.x = 128.0f;
    color.y = 128.0f;
    color.z = 128.0f;
    color.w = 128.0f;
    for (j = 0; j < bambooCount; ++j) {
        if (!bamboo[j].delay) {
            switch (bamboo[j].state) {
            case FullStalk:
                stalk = &bamboo[j].full;
                object = bamboo[j].full.geometry;
                break;
            case ShortStalk:
                stalk = &bamboo[j].shortened;
                object = bamboo[j].shortened.geometry;
                break;
            default:
                stalk = &bamboo[j].stump;
                object = bamboo[j].stump.geometry;
            }
            // Retail checks the source category on the full-height form
            // even when testing contact with a shortened stalk.
            if (stalk->source && (bamboo[j].full.source->category <= 4 ||
                                  bamboo[j].full.source->category == 1100) && stalk->contactType) {
                height = stalk->source->position.y - object->origin.y;
                if (height >= -300.0f) {
                    if (bamboo[j].state == FullStalk || bamboo[j].state == ShortStalk) {
                        index = freeShardSlot();
                        if (index != -1) {
                            shardSlots[index].flags |= ShardActive | ShardStarting;
                            shardSlots[index].prop = (unsigned char)bamboo[j].variety;
                            if (bamboo[j].state == FullStalk)
                                shardSlots[index].mode = 0;
                            else
                                shardSlots[index].mode = 1;
                            copyVector(&shardSlots[index].task->launch, &bamboo[j].position);
                        }
                        bamboo[j].state = Stump;
                        bamboo[j].flags |= DrawBamboo;
                        bamboo[j].delay = 30;
                        playActorSound(3069, stalk);
                        bamboo[j].full.geometry->flags |= GroupDisabled;
                        bamboo[j].shortened.geometry->flags |= GroupDisabled;
                        bamboo[j].stump.geometry->flags &= ~GroupDisabled;
                    }
                } else if (bamboo[j].state == FullStalk) {
                    index = freeShardSlot();
                    if (index != -1) {
                        shardSlots[index].flags |= ShardActive | ShardStarting;
                        shardSlots[index].prop = (unsigned char)bamboo[j].variety;
                        shardSlots[index].mode = 2;
                        copyVector(&shardSlots[index].task->launch, &bamboo[j].position);
                    }
                    bamboo[j].state = ShortStalk;
                    bamboo[j].flags |= DrawBamboo;
                    bamboo[j].delay = 30;
                    playActorSound(3069, stalk);
                    bamboo[j].full.geometry->flags |= GroupDisabled;
                    bamboo[j].shortened.geometry->flags &= ~GroupDisabled;
                    bamboo[j].stump.geometry->flags |= GroupDisabled;
                }
            }
        }
        if (bamboo[j].flags & DrawBamboo) {
            switch (bamboo[j].state) {
            case FullStalk:  DRAW_FORM(0); break;
            case ShortStalk: DRAW_FORM(1); break;
            case Stump:      DRAW_FORM(2);
            }
        }
    }
}
