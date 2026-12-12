#pragma once

#include "game_math.h"

struct ViewState {
    Vec4 up;
    Vec4 forward;
    Vec4 eye;
    Matrix4 view;
    Matrix4 viewProjection;
};

extern ViewState *activeView;
