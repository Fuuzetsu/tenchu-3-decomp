#pragma once

#include "sky_mesh.h"
#include "view.h"

extern int skyTextures[3];
extern Vec4 skyStars[32];
extern int effectViewIndex;
extern ApiMatrix skyProjection[3], skyWorld[3];
extern Camera *skyCamera;
void drawSkyGrid(int viewport, float offset);
void drawSkyRings(int viewport, float offset);
void drawSkyDome(int layer, int viewport);
void drawLandscape(int layer, int viewport);
void drawSkyStars(int layer, int viewport);
void drawSky(int viewport);
