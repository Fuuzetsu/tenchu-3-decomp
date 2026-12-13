#pragma once

#include "light_patch.h"

// The WIND callback indexes seven five-float records from this block.
// The last two overlap the padding and the first two stage boxes.
union Stage0Regions {
    struct {
        RaisedArea views[5];
        float padding;
        StageBox boxes[4];
    } map;
    RaisedArea wind[7];
};

extern Stage0Regions stage0Regions;
