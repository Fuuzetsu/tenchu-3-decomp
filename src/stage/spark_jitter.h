#pragma once

#define SPARK_JITTER(vector, scale) \
    (vector).x = (randomUnit() + -0.5f) * scale; \
    (vector).y = (randomUnit() + -0.5f) * scale; \
    (vector).z = (randomUnit() + -0.5f) * scale; \
    (vector).w = 0
