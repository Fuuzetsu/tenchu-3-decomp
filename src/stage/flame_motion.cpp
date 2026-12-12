#include "flame_effects.h"
#include "wind.h"

#define CANDLE
#define INITIAL_SIZE 6.0f
#define SIZE_STEP 0.15f
#define LIFETIME 30
#define ACCELERATION 0.04f
#define DRIFT 0.2f
void updateCandleFire(CandleTask *task, FireParticles *effect, int index)
#include "flame_motion.inl"

#define CANDLE
#define SMOKE
#define RISE 3.0f
#define INITIAL_SIZE 2.0f
#define SIZE_STEP 0.1f
#define LIFETIME 50
#define ACCELERATION 0.04f
#define DRIFT 0.2f
void updateCandleSmoke(CandleTask *task, SmokeParticles *effect, int index)
#include "flame_motion.inl"

#define INITIAL_SIZE 20.0f
#define SIZE_STEP 0.4f
#define LIFETIME 30
#define ACCELERATION 0.25f
#define DRIFT 1.0f
void updateTorchFire(TorchTask *task, TorchParticles *effect, int index)
#include "flame_motion.inl"

#define CORE
#define INITIAL_SIZE 40.0f
#define SIZE_STEP 0.4f
#define LIFETIME 30
#define ACCELERATION 0.5f
#define DRIFT 1.0f
void updateTorchCore(TorchTask *task, TorchCore *effect, int index)
#include "flame_motion.inl"

#define SMOKE
#define RISE 10.0f
#define INITIAL_SIZE 20.0f
#define SIZE_STEP 1.0f
#define LIFETIME 60
#define ACCELERATION 0.25f
#define DRIFT 1.0f
void updateTorchSmoke(TorchTask *task, SmokeParticles *effect, int index)
#include "flame_motion.inl"
