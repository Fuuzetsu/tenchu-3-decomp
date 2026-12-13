#include "attachment.h"
#include "screen.h"

extern int effectViewIndex;

#define UPDATE_RIBBON updateSolidTrail
#define DRAW_RIBBON drawSolidTrail
#include "attachment_ribbon.inl"
#undef UPDATE_RIBBON
#undef DRAW_RIBBON

#define CAPTURE_RIBBON
#define UPDATE_RIBBON updateCaptureTrail
#define DRAW_RIBBON drawCaptureTrail
#include "attachment_ribbon.inl"
