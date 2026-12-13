#include "controller.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "flame_effects.h"
#include "screen.h"
#include "screen_capture.h"

// The hot centre refracts the last captured image. Its diamond samples
// screen coordinates in pixels, with a fresh random offset at each corner.
void renderTorchCore(TorchTask *task, TorchCore *effect, int viewIndex)
#include "capture_diamond.inl"
