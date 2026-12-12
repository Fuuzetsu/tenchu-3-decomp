#pragma once

enum { LegacyFileCount = 543 };
extern const char *legacyFiles[LegacyFileCount];
extern int legacyNormalIds[7];
extern int *legacyStageLists[35], *stageClothLists[32];
extern struct MediaArchive legacyArchive;
unsigned char *readLegacyFile(const char *filename);

extern struct ModelAttachment stageCloth[20];
extern int stageClothCount, stageClothFile;
int loadStageCloth(int stage);
void releaseStageCloth();
void updateStageCloth();
void drawStageCloth();
