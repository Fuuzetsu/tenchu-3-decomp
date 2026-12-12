#include "linkage.h"
#include "mission_event.h"

// Offsets and lengths in sectors, grouped by stage then player.
#define BLOCK(first, count) {(first) * 2048, (count) * 2048}

DATA_SECTION StageCaptions captionsJapanese[17] = {
    {{BLOCK(0, 1), BLOCK(0, 1), BLOCK(0, 1)}},
    {{BLOCK(1, 1), BLOCK(1, 1), BLOCK(0, 0)}},
    {{BLOCK(2, 1), BLOCK(2, 1), BLOCK(1, 1)}},
    {{BLOCK(3, 1), BLOCK(3, 1), BLOCK(2, 1)}},
    {{BLOCK(4, 1), BLOCK(4, 1), BLOCK(3, 1)}},
    {{BLOCK(5, 1), BLOCK(0, 0), BLOCK(4, 1)}},
    {{BLOCK(6, 1), BLOCK(6, 1), BLOCK(5, 1)}},
    {{BLOCK(7, 1), BLOCK(7, 1), BLOCK(0, 0)}},
    {{BLOCK(8, 1), BLOCK(8, 1), BLOCK(0, 0)}},
    {{BLOCK(9, 1), BLOCK(9, 1), BLOCK(0, 0)}},
    {{BLOCK(10, 1), BLOCK(10, 2), BLOCK(0, 0)}},
    {{BLOCK(11, 1), BLOCK(12, 1), BLOCK(0, 0)}},
    {{BLOCK(0, 0), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(0, 0), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(0, 0), BLOCK(0, 0)}},
};

DATA_SECTION StageCaptions captionsEnglish[17] = {
    {{BLOCK(0, 1), BLOCK(0, 1), BLOCK(0, 2)}},
    {{BLOCK(1, 1), BLOCK(1, 1), BLOCK(0, 0)}},
    {{BLOCK(2, 1), BLOCK(2, 1), BLOCK(2, 1)}},
    {{BLOCK(3, 1), BLOCK(3, 1), BLOCK(3, 1)}},
    {{BLOCK(4, 1), BLOCK(4, 1), BLOCK(4, 1)}},
    {{BLOCK(5, 1), BLOCK(5, 1), BLOCK(5, 1)}},
    {{BLOCK(6, 1), BLOCK(6, 1), BLOCK(6, 1)}},
    {{BLOCK(7, 1), BLOCK(7, 1), BLOCK(0, 0)}},
    {{BLOCK(8, 1), BLOCK(8, 1), BLOCK(0, 0)}},
    {{BLOCK(9, 1), BLOCK(9, 1), BLOCK(0, 0)}},
    {{BLOCK(10, 1), BLOCK(10, 2), BLOCK(0, 0)}},
    {{BLOCK(11, 1), BLOCK(12, 1), BLOCK(0, 0)}},
    {{BLOCK(13, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(14, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(15, 1), BLOCK(13, 1), BLOCK(7, 1)}},
    {{BLOCK(16, 1), BLOCK(14, 1), BLOCK(8, 1)}},
};

DATA_SECTION StageCaptions captionsFrench[17] = {
    {{BLOCK(0, 1), BLOCK(0, 1), BLOCK(0, 2)}},
    {{BLOCK(1, 1), BLOCK(1, 1), BLOCK(0, 0)}},
    {{BLOCK(2, 1), BLOCK(2, 1), BLOCK(2, 1)}},
    {{BLOCK(3, 1), BLOCK(3, 1), BLOCK(3, 1)}},
    {{BLOCK(4, 1), BLOCK(4, 1), BLOCK(4, 1)}},
    {{BLOCK(5, 1), BLOCK(5, 1), BLOCK(5, 1)}},
    {{BLOCK(6, 1), BLOCK(6, 1), BLOCK(6, 1)}},
    {{BLOCK(7, 1), BLOCK(7, 1), BLOCK(0, 0)}},
    {{BLOCK(8, 1), BLOCK(8, 1), BLOCK(0, 0)}},
    {{BLOCK(9, 1), BLOCK(9, 1), BLOCK(0, 0)}},
    {{BLOCK(10, 2), BLOCK(10, 2), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(12, 2), BLOCK(0, 0)}},
    {{BLOCK(14, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(15, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(13, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(16, 1), BLOCK(14, 1), BLOCK(7, 1)}},
    {{BLOCK(17, 1), BLOCK(15, 1), BLOCK(8, 1)}},
};

DATA_SECTION StageCaptions captionsGerman[17] = {
    {{BLOCK(0, 1), BLOCK(0, 1), BLOCK(0, 2)}},
    {{BLOCK(1, 1), BLOCK(1, 1), BLOCK(0, 0)}},
    {{BLOCK(2, 1), BLOCK(2, 1), BLOCK(2, 1)}},
    {{BLOCK(3, 1), BLOCK(3, 1), BLOCK(3, 1)}},
    {{BLOCK(4, 1), BLOCK(4, 1), BLOCK(4, 1)}},
    {{BLOCK(5, 1), BLOCK(5, 1), BLOCK(5, 1)}},
    {{BLOCK(6, 1), BLOCK(6, 1), BLOCK(6, 1)}},
    {{BLOCK(7, 1), BLOCK(7, 1), BLOCK(0, 0)}},
    {{BLOCK(8, 1), BLOCK(8, 1), BLOCK(0, 0)}},
    {{BLOCK(9, 1), BLOCK(9, 1), BLOCK(0, 0)}},
    {{BLOCK(10, 2), BLOCK(10, 2), BLOCK(0, 0)}},
    {{BLOCK(12, 2), BLOCK(12, 2), BLOCK(0, 0)}},
    {{BLOCK(15, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(16, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(14, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(17, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(18, 1), BLOCK(0, 0), BLOCK(0, 0)}},
};

DATA_SECTION StageCaptions captionsSpanish[17] = {
    {{BLOCK(0, 1), BLOCK(0, 1), BLOCK(0, 2)}},
    {{BLOCK(1, 1), BLOCK(1, 1), BLOCK(0, 0)}},
    {{BLOCK(2, 1), BLOCK(2, 1), BLOCK(2, 1)}},
    {{BLOCK(3, 1), BLOCK(3, 1), BLOCK(3, 1)}},
    {{BLOCK(4, 1), BLOCK(4, 1), BLOCK(4, 1)}},
    {{BLOCK(5, 1), BLOCK(5, 1), BLOCK(5, 1)}},
    {{BLOCK(6, 1), BLOCK(6, 1), BLOCK(6, 1)}},
    {{BLOCK(7, 1), BLOCK(7, 1), BLOCK(0, 0)}},
    {{BLOCK(8, 1), BLOCK(8, 1), BLOCK(0, 0)}},
    {{BLOCK(9, 1), BLOCK(9, 1), BLOCK(0, 0)}},
    {{BLOCK(10, 2), BLOCK(10, 2), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(12, 2), BLOCK(0, 0)}},
    {{BLOCK(14, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(15, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(13, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(16, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(17, 1), BLOCK(0, 0), BLOCK(0, 0)}},
};

DATA_SECTION StageCaptions captionsItalian[17] = {
    {{BLOCK(0, 1), BLOCK(0, 1), BLOCK(0, 2)}},
    {{BLOCK(1, 1), BLOCK(1, 1), BLOCK(0, 0)}},
    {{BLOCK(2, 1), BLOCK(2, 1), BLOCK(2, 1)}},
    {{BLOCK(3, 1), BLOCK(3, 1), BLOCK(3, 1)}},
    {{BLOCK(4, 1), BLOCK(4, 1), BLOCK(4, 1)}},
    {{BLOCK(5, 1), BLOCK(5, 1), BLOCK(5, 1)}},
    {{BLOCK(6, 1), BLOCK(6, 1), BLOCK(6, 1)}},
    {{BLOCK(7, 1), BLOCK(7, 1), BLOCK(0, 0)}},
    {{BLOCK(8, 1), BLOCK(8, 1), BLOCK(0, 0)}},
    {{BLOCK(9, 1), BLOCK(9, 1), BLOCK(0, 0)}},
    {{BLOCK(10, 1), BLOCK(10, 2), BLOCK(0, 0)}},
    {{BLOCK(11, 1), BLOCK(12, 2), BLOCK(0, 0)}},
    {{BLOCK(13, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(14, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(15, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(16, 1), BLOCK(0, 0), BLOCK(0, 0)}},
};

DATA_SECTION StageCaptions captionsExtra[17] = {
    {{BLOCK(0, 1), BLOCK(0, 1), BLOCK(0, 2)}},
    {{BLOCK(1, 1), BLOCK(1, 1), BLOCK(0, 0)}},
    {{BLOCK(2, 1), BLOCK(2, 1), BLOCK(2, 1)}},
    {{BLOCK(3, 1), BLOCK(3, 1), BLOCK(3, 1)}},
    {{BLOCK(4, 1), BLOCK(4, 1), BLOCK(4, 1)}},
    {{BLOCK(5, 1), BLOCK(5, 1), BLOCK(5, 1)}},
    {{BLOCK(6, 1), BLOCK(6, 1), BLOCK(6, 1)}},
    {{BLOCK(7, 1), BLOCK(7, 1), BLOCK(0, 0)}},
    {{BLOCK(8, 1), BLOCK(8, 1), BLOCK(0, 0)}},
    {{BLOCK(9, 1), BLOCK(9, 1), BLOCK(0, 0)}},
    {{BLOCK(10, 1), BLOCK(10, 2), BLOCK(0, 0)}},
    {{BLOCK(11, 1), BLOCK(12, 1), BLOCK(0, 0)}},
    {{BLOCK(13, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(14, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(12, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(15, 1), BLOCK(0, 0), BLOCK(0, 0)}},
    {{BLOCK(16, 1), BLOCK(0, 0), BLOCK(0, 0)}},
};

#undef BLOCK

DATA_SECTION StageCaptions *captionTables[7] = {
    captionsJapanese, captionsEnglish, captionsFrench, captionsGerman,
    captionsSpanish, captionsItalian, captionsExtra
};
