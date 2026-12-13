#include "lens_flare.h"
#include "linkage.h"

DATA_SECTION FlareTile flareTiles[4] = {
    { 2056, 2056, 3064, 3064 },
    { 3080, 520, 3576, 1016 },
    { 2568, 3080, 3064, 3576 },
    { 2568, 1032, 3064, 1528 },
};

DATA_SECTION FlareLayer redHalo[] = {
    { 337, int(0x0f08080b),   0, 2, 0 },
};

DATA_SECTION FlareLayer longFlare[] = {
    { 163, int(0x8053525c),   0, 0, 0 },
    { 216, int(0x80070a12),   0, 1, 0 },
    { 320, int(0x80070f12),   0, 2, 0 },
    {  35, int(0x8000040a), 160, 2, 0 },
    {  15, int(0x8000040a), 280, 2, 0 },
    {  15, int(0x8000040a), 320, 2, 0 },
    {  35, int(0x8000040a), 340, 2, 0 },
    {  25, int(0x8010090e), 360, 2, 0 },
    {  10, int(0x8000040a), 380, 2, 0 },
    {  15, int(0x8000040a), 410, 2, 0 },
    {  36, int(0x8000040a), 438, 2, 0 },
    { 100, int(0x0f122942), 447, 2, 0 },
    { 111, int(0x80000401), 457, 3, 0 },
};

DATA_SECTION FlareLayer warmFlare[] = {
    { 163, int(0x8053525c),   0, 0, 0 },
    { 216, int(0x80070a12),   0, 1, 0 },
    { 320, int(0x80070f12),   0, 2, 0 },
    {  35, int(0x80000b17), 160, 2, 0 },
    {  10, int(0x80000b17), 220, 2, 0 },
    {  15, int(0x80000b17), 280, 2, 0 },
    {  15, int(0x80000b17), 320, 2, 0 },
    {  35, int(0x80000b17), 340, 2, 0 },
    {  25, int(0x80121224), 360, 2, 0 },
    {  10, int(0x80000b17), 380, 2, 0 },
    {  15, int(0x51090d17), 410, 2, 0 },
    { 100, int(0x0eff3c4d), 440, 1, 0 },
};

DATA_SECTION FlareLayer dimHalo[] = {
    { 163, int(0x6053525c),   0, 0, 0 },
    { 216, int(0x60070a12),   0, 1, 0 },
    { 320, int(0x60070f12),   0, 2, 0 },
};

DATA_SECTION FlareLayer dimFlare[] = {
    { 163, int(0x6053525c),   0, 0, 0 },
    { 216, int(0x60070a12),   0, 1, 0 },
    { 320, int(0x60070f12),   0, 2, 0 },
    {  35, int(0x60000b17), 160, 2, 0 },
    {  10, int(0x60000b17), 220, 2, 0 },
    {  15, int(0x60000b17), 280, 2, 0 },
    {  15, int(0x60000b17), 320, 2, 0 },
    {  35, int(0x60000b17), 340, 2, 0 },
    {  25, int(0x60121224), 360, 2, 0 },
    {  10, int(0x60000b17), 380, 2, 0 },
    {  15, int(0x60000b17), 410, 2, 0 },
    { 100, int(0x60000b17), 440, 3, 0 },
};

DATA_SECTION FlareLayer warmFlareAlt[] = {
    { 163, int(0x8053525c),   0, 0, 0 },
    { 216, int(0x80070a12),   0, 1, 0 },
    { 320, int(0x80070f12),   0, 2, 0 },
    {  35, int(0x80000b17), 160, 2, 0 },
    {  10, int(0x80000b17), 220, 2, 0 },
    {  15, int(0x80000b17), 280, 2, 0 },
    {  15, int(0x80000b17), 320, 2, 0 },
    {  35, int(0x80000b17), 340, 2, 0 },
    {  25, int(0x80121224), 360, 2, 0 },
    {  10, int(0x80000b17), 380, 2, 0 },
    {  15, int(0x51090d17), 410, 2, 0 },
    { 100, int(0x0eff3c4d), 440, 1, 0 },
};

DATA_SECTION FlareLayer darkFlare[] = {
    { 163, int(0x801b1b1e),   0, 0, 1 },
    { 216, int(0x80020306),   0, 1, 1 },
    { 320, int(0x80010103),   0, 2, 1 },
    {  35, int(0x8000040a), 160, 2, 0 },
    {  15, int(0x8000040a), 280, 2, 0 },
    {  15, int(0x8000040a), 320, 2, 0 },
    {  35, int(0x8000040a), 340, 2, 0 },
    {  25, int(0x8010090e), 360, 2, 0 },
    {  10, int(0x8000040a), 380, 2, 0 },
    {  15, int(0x8000040a), 410, 2, 0 },
    {  36, int(0x8000040a), 438, 2, 0 },
    { 100, int(0x0f122942), 447, 2, 0 },
    { 111, int(0x80000401), 457, 3, 0 },
};

DATA_SECTION FlareLayer darkFlareAlt[] = {
    { 163, int(0x801b1b1e),   0, 0, 1 },
    { 216, int(0x80020306),   0, 1, 1 },
    { 320, int(0x80010103),   0, 2, 1 },
    {  35, int(0x8000040a), 160, 2, 0 },
    {  15, int(0x8000040a), 280, 2, 0 },
    {  15, int(0x8000040a), 320, 2, 0 },
    {  35, int(0x8000040a), 340, 2, 0 },
    {  25, int(0x8010090e), 360, 2, 0 },
    {  10, int(0x8000040a), 380, 2, 0 },
    {  15, int(0x8000040a), 410, 2, 0 },
    {  36, int(0x8000040a), 438, 2, 0 },
    { 100, int(0x0f122942), 447, 2, 0 },
    { 111, int(0x80000401), 457, 3, 0 },
};

DATA_SECTION FlareLayer goldHalo[] = {
    { 163, int(0x8053938d),   0, 0, 0 },
    { 216, int(0x800b1d2a),   0, 1, 0 },
    { 320, int(0x800e2429),   0, 2, 0 },
};

DATA_SECTION FlareLayer kaguraFlare[] = {
    { 163, int(0x80a1525c),   0, 0, 0 },
    { 216, int(0x80240a12),   0, 1, 0 },
    { 320, int(0x801b0f12),   0, 2, 0 },
    {  35, int(0x26800b17), 160, 2, 0 },
    {  10, int(0x26800b17), 220, 2, 0 },
    {  15, int(0x26800b17), 280, 2, 0 },
    {  15, int(0x26800b17), 320, 2, 0 },
    {  35, int(0x26800b17), 340, 2, 0 },
    {  25, int(0x26801224), 360, 2, 0 },
    {  10, int(0x26800b17), 380, 2, 0 },
    {  15, int(0x512c0d17), 410, 2, 0 },
    { 100, int(0x0eff3c4d), 440, 1, 0 },
};

DATA_SECTION FlareLayer brightHalo[] = {
    { 163, int(0x8053525c),   0, 0, 0 },
    { 216, int(0x80070a12),   0, 1, 0 },
    { 320, int(0x80070f12),   0, 2, 0 },
};

#define FLARE(layers) { layers, sizeof(layers) / sizeof(FlareLayer) }

DATA_SECTION FlarePattern flarePatterns[11] = {
    FLARE(redHalo),
    FLARE(longFlare),
    FLARE(warmFlare),
    FLARE(dimHalo),
    FLARE(dimFlare),
    FLARE(warmFlareAlt),
    FLARE(darkFlare),
    FLARE(darkFlareAlt),
    FLARE(goldHalo),
    FLARE(kaguraFlare),
    FLARE(brightHalo),
};
