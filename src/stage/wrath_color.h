#pragma once

#define WRATH_COLOR(alpha, rgb) \
    ((unsigned(alpha) << 24) | (((rgb) & 0xff) << 16) | ((rgb) & 0xff00) | (((rgb) & 0xff0000) >> 16))
