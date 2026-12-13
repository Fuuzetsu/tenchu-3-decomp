#pragma once

struct Actor;
struct Vec4;
struct AreaBinding;

extern unsigned short stage5AreaLayer;
extern unsigned *stage5DrawTable, stage5DrawMasks[18];
extern AreaBinding *stage9EventBindings;

void createStage4Gate();
void createStage30Gate();

int queryStage0Box(Vec4 *position);
void updateStage0Area(Vec4 *focus);
void updateStage0Alternate(Vec4 *focus);
int inTowerView();
void updateStage16Area(Vec4 *focus);

int queryStage1Box(Vec4 *position);
int stage1FallZone(const Vec4 *position, int layer);
void updateStage1Area(Vec4 *focus);

int queryStage2Box(Vec4 *position);
int stage2FallZone(const Vec4 *position, int layer);
void updateStage2Area(Vec4 *focus);
void updateStage2Storm(Vec4 *focus);

int queryStage3Box(Vec4 *position);
void updateStage3Area(Vec4 *focus);

int queryStage4Box(Vec4 *position);
int stage4FallZone(const Vec4 *position, int layer);
void updateStage4Area(Vec4 *focus);

void updateStage5Area(Vec4 *focus);

int queryStage6Box(Vec4 *position);
int stage6FallZone(const Vec4 *position, int layer);
void updateStage6Area(Vec4 *focus);

int stage7FallZone(const Vec4 *position, int layer);
unsigned stage7ActorResponse(Actor *actor, Vec4 *position, float *heading);
int checkStage7Zone();
void updateStage7Area(Vec4 *focus);

int stage8FallZone(const Vec4 *position, int layer);
void updateStage8Area(Vec4 *focus);

int stage9FallZone(const Vec4 *position, int layer);
void updateStage9Area(Vec4 *focus);
void updateStage9SwapArea(Vec4 *focus);
int getStageSwapCount();

int queryStage17Box(Vec4 *position);
void updateStage17Area(Vec4 *focus);

void updateStage18Area(Vec4 *focus);

void updateStage26Area(Vec4 *focus);

int queryStage29Box(Vec4 *position);
void updateStage29Area(Vec4 *focus);

int stage30FallZone(const Vec4 *position, int layer);
void updateStage30Area(Vec4 *focus);

signed char stage7AreaAt(const Vec4 *position);
