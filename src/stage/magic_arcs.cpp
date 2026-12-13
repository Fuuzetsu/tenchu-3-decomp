#include "cut_quad.h"
#include "magic_spark.h"

#define ARC_OWNER MagicSpark
#define ARC_COLOR 0x9b5a4b

#define ADDITIVE_ARCS 5
#define ARC_RADIUS 20
#define DRAW_LINES renderSparkRays
#define DRAW_POINTS renderRayPoints
#define LAYER SparkRays
#include "magic_arcs.inl"

#define ADDITIVE_ARCS 2
#define ARC_RADIUS 40
#define DRAW_LINES renderSparkBolts
#define DRAW_POINTS renderBoltPoints
#define LAYER SparkBolts
#define VERTICAL_BOLTS
#include "magic_arcs.inl"
