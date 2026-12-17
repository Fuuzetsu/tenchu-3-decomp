#pragma once

#include "stealth.h"

struct StealthStep {
    float z, x;
    Actor *partner, *victim;
};
