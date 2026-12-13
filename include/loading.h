#pragma once

#include "game_math.h"
#include "mission.h"

struct RouteCommand {
    enum Type { SetOrigin, Travel, Pan, End };
    short op, stage;
    float x, y, duration;
};

struct TrailPoint {
    int active;
    float x, y, size;
};

struct LoadingScreen : Task {
    unsigned phase;
    int routePhase, hintTime;
    unsigned stage;
    unsigned trailTime;
    float startX, startY, endX, endY, centerX, centerY;
    float alpha, position, speed, zoom, labelWidth;
    float angle, unknown64, originX, originY, targetX, targetY;
    int *status;
    int age, timer;
    short fromStage, toStage, originAlpha, unknown8a;
    RouteCommand *command;
    SpritePacket marker;
    RectPacket bars[2];
    TrailPoint points[256];
    SpritePacket origin, destination;
    TexturedPacket arrow;
};

extern int loadingScreenActive;
extern RouteCommand *loadingRoutes[3][10], *extraRoutes[3][2];

void updateLoadingScreen(void *data);
int advanceRoute(LoadingScreen *screen);
int readRouteCommand(LoadingScreen *screen);
void sampleLoadingTrail(Vec4 *out, const Vec4 *points, float t, int index);
void drawLoadingHints(float alpha, int time);
