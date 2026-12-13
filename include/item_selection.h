#pragma once

#include "archive.h"
#include "item_window.h"
#include "model_frame.h"
#include "sprite.h"

enum ItemWarning { StackFull = 1, AllowanceUsed, NoFreeSlot, TooExpensive };

struct ItemSelection : Task {
    Vec4 *eyes, *targets;
    ItemWindow *window;
    unsigned unknown2c[2];
    unsigned *choice;
    unsigned char *archive, *entrance, *exitCamera;
    int *geometry;
    unsigned char *textures;
    int phase, frames, funds;
    float angle;
    short remaining, messageTime, stage;
    signed char cursor, unknown63, message;
    unsigned char loaded, unknown66[0x22];
    SpritePacket labels[5];
    ModelLighting models[32];
    StageDrawNode room;
    ModelLighting tree;
};

ItemSelection *openItemSelection(unsigned *choice);
void loadItemSelection(void *data);
void enterItemRoom(void *data);
void updateItemSelection(void *data);
void leaveItemRoom(void *data);

struct ItemRoomDirectory {
    ArchiveEntry pages[7][23];
    int stageTree[12];
    int treeFiles[4];
};

// Stages above 10 use a lookup offset by 19 entries. Stage 17
// reaches back into the final unused page of the seventh directory.
// The second lookup accepts IDs 6..9 for the four tree meshes.
union ItemRoomIndex {
    ItemRoomDirectory directory;
    struct {
        unsigned char prefix[7 * 23 * sizeof(ArchiveEntry) - 19 * sizeof(int)];
        int stageTree[31];
    } extra;
    struct {
        unsigned char prefix[7 * 23 * sizeof(ArchiveEntry) + 6 * sizeof(int)];
        int files[10];
    } trees;
};

struct ItemCell {
    short x, y, u, v, width, height;
    float targetX;
};

extern SceneFile itemSelectionFiles[6];
extern ItemRoomIndex itemRoomIndex;
extern int displayMesh[66], itemModelOffsets[60];
extern Vec4 itemPositions[3][32];
extern SpriteLayout itemLabels[9], itemDescriptions[60], itemMessages[5];
extern ItemCell itemCells[32];
