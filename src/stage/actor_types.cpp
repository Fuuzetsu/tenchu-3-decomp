#include "actor_cues.h"
#include "actor_dispatch.h"
#include "actor_profiles.h"
#include "bs00_actions.h"
#include "bs01_actions.h"
#include "bs02_actions.h"
#include "bs03_actions.h"
#include "bs04_actions.h"
#include "bs05_actions.h"
#include "bs16_actions.h"
#include "linkage.h"

// Round the inputs to float and keep the product wide until the final conversion.
#define RADIANS(degrees) ((float)((double)(degrees) * 3.1415927f / 180))

// The first pair of IDs selects logic and appearance independently.
// Directory slots can share a whole record or just some of its tables.
// Each record groups IDs and clash settings, cue and dispatch tables,
// collision size and health, movement rates, vision and combat settings.

// Directory 0, 97
DATA_SECTION ActorType rikimaruProfile = {
    0, 2, 2, 1, 0, 0, 25,
    rikimaruVoices, rikimaruBlends, rikimaruActions,
    rikimaruBehaviors, rikimaruAnimations, rikimaruFrameEvents,
    50, -170, 25, 30, 100,
    3.5f, 3.5f, 5.5f, 3.5f, RADIANS(30), 3.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 0, 50, 0
};

DATA_SECTION ActorType ayameProfile = {
    1, 6, 3, 20, 0, 0, 25,
    rikimaruVoices, ayameBlends, ayameActions,
    ayameBehaviors, ayameAnimations, ayameFrameEvents,
    50, -165, 25, 30, 100,
    3.5f, 3.5f, 6, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 0, 50, 0
};

DATA_SECTION ActorType tesshuProfile = {
    2, 9, 4, 3, 0, 0, 25,
    rikimaruVoices, tesshuBlends, tesshuActions,
    tesshuBehaviors, tesshuAnimations, tesshuFrameEvents,
    50, -170, 25, 30, 100,
    3.5f, 3.5f, 5.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 0, 30, 0
};

DATA_SECTION ActorType npc00Type3Profile = {
    3, 64, 500, 0, 0, 0, 0,
    npc00Type3Voices, npc00Type3Blends, npc00Type3Actions,
    npc00Type3Behaviors, npc00Type3Animations, npc00Type3Events,
    45, -162, 25, 30, 5,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    2, 0, 20, 50, 0
};

DATA_SECTION ActorType npc01Type4Profile = {
    4, 65, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc02Type5Profile = {
    5, 66, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc03Type6Profile = {
    6, 67, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

// Directory 7
DATA_SECTION ActorType npc04Type7Profile = {
    10, 68, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc05Type8Profile = {
    8, 69, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 50, 0
};

// Directory 9, 12, 13, 14, 15, 16
DATA_SECTION ActorType npc06Type9Profile = {
    9, 70, 500, 0, 0, 0, 0,
    npc06Type9Voices, npc06Type9Blends, npc06Type9Actions,
    npc06Type9Behaviors, npc06Type9Animations, npc06Type9Events,
    50, -168, 25, 30, 30,
    2, 1.2f, 2.8f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 50, 0
};

DATA_SECTION ActorType npc07Type10Profile = {
    10, 71, 5100, 0, 0, 0, 0,
    npc07Type10Voices, em12Type10Blends, npc07Type10Actions,
    npc07Type10Behaviors, em12Type10Animations, npc07Type10Events,
    70, -100, 25, 30, 1,
    1.5f, 1.5f, 9.2f, -1, RADIANS(4), 1,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType npc08Type11Profile = {
    11, 72, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType civilianType17Profile = {
    17, 78, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc13Type18Profile = {
    18, 79, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc14Type19Profile = {
    19, 80, 5300, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc15Type20Profile = {
    20, 81, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc16Type21Profile = {
    21, 82, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType npc17Type22Profile = {
    22, 83, 5300, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

DATA_SECTION ActorType bs00Type23Profile = {
    23, 12, 9000, 8, 2, 2, 25,
    bs00Type23Voices, bs00Type23Blends, bs00Type23Actions,
    bs00Type23Behaviors, bs00Type23Animations, bs00Events,
    60, -200, 25, 30, 150,
    0.5f, 0.5f, 4, -1, RADIANS(1), 0.8f,
    2500, RADIANS(35), RADIANS(75),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs01Type24Profile = {
    24, 15, 9000, 30, 2, 2, 25,
    bs01Type24Voices, bs01Type86Blends, bs01Type24Actions,
    bs01Type24Behaviors, bs01Type86Animations, bs01Events,
    50, -200, 25, 30, 100,
    1.5f, 1.5f, 6.5f, -2, RADIANS(2.5f), 1.8f,
    2500, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs20Type25Profile = {
    25, 16, 9000, 0, 2, 2, 25,
    bs20Type25Voices, bs02Type87Blends, bs20Type25Actions,
    bs20Type25Behaviors, bs20Type25Animations, bs02Events,
    50, -180, 25, 30, 100,
    1, 1, 6.5f, -2.5f, RADIANS(2), 1.8f,
    1500, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs02Type26Profile = {
    26, 17, 9000, 0, 2, 2, 25,
    bs20Type25Voices, bs02Type26Blends, bs02Type26Actions,
    bs20Type25Behaviors, bs02Type87Animations, bs02Events,
    50, -180, 25, 30, 150,
    1, 1, 6.5f, -2.5f, RADIANS(2), 1.8f,
    1500, RADIANS(15), RADIANS(65),
    0, 200, 120, 50, 0
};

DATA_SECTION ActorType bs02Type27Profile = {
    27, 17, 9000, 0, 2, 2, 25,
    bs20Type25Voices, bs02Type87Blends, bs02Type26Actions,
    bs20Type25Behaviors, bs02Type87Animations, bs02Events,
    50, -180, 25, 30, 200,
    1, 1, 6.5f, -2.5f, RADIANS(2), 1.8f,
    1500, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs03Type28Profile = {
    28, 18, 9200, 10, 2, 2, 25,
    bs03Type28Voices, bs03Type28Blends, bs03Type28Actions,
    bs03Type28Behaviors, bs03Type28Animations, bs03Events,
    90, -310, 25, 30, 200,
    2.5f, 2.5f, 6, -1, RADIANS(2), 1.5f,
    2500, RADIANS(20), RADIANS(70),
    2, 200, 40, 30, 0
};

DATA_SECTION ActorType bs04Type29Profile = {
    29, 19, 9000, 0, 2, 2, 25,
    bs04Type29Voices, bs04Type29Blends, bs04Type29Actions,
    bs04Type29Behaviors, bs04Type29Animations, bs04Events,
    70, -250, 25, 30, 150,
    2, 2, 8, -3, RADIANS(2), 2,
    1500, RADIANS(15), RADIANS(65),
    1, 200, 20, 25, 0
};

DATA_SECTION ActorType bs05Type30Profile = {
    30, 20, 9100, 32, 2, 2, 25,
    bs05Type30Voices, bs05Type30Blends, bs05Type30Actions,
    bs05Type30Behaviors, bs05Type90Animations, bs05Events,
    50, -180, 25, 30, 80,
    1.8f, 1.8f, 5.2f, -1.8f, RADIANS(1.4f), 2,
    1500, RADIANS(10), RADIANS(60),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs06Type31Profile = {
    31, 21, 9000, 0, 2, 2, 25,
    bs06Type31Voices, bs06Type91Blends, bs06Type31Actions,
    bs06Type31Behaviors, bs06Type91Animations, bs06Type31Events,
    40, -200, 25, 30, 60,
    0.8f, 0.5f, 4.5f, -1, RADIANS(1), 0.8f,
    3000, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

// Directory 32, 44
DATA_SECTION ActorType bs18Type32Profile = {
    44, 30, 9000, 14, 2, 2, 25,
    bs18Type32Voices, bs18Type92Blends, bs18Type32Actions,
    bs18Type32Behaviors, bs18Type92Animations, bs18Type32Events,
    50, -178, 25, 30, 100,
    1.25f, 1.25f, 5, -1.5f, RADIANS(2), 3,
    1600, RADIANS(20), RADIANS(70),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs08Type33Profile = {
    33, 23, 9100, 9, 2, 2, 25,
    bs08Type33Voices, bs08Type93Blends, bs08Type33Actions,
    bs08Type33Behaviors, bs08Type33Animations, bs08Type33Events,
    65, -178, 25, 30, 100,
    2, 3, 6, -3, RADIANS(2), 2,
    1500, RADIANS(20), RADIANS(70),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs08Type34Profile = {
    34, 23, 9100, 9, 2, 2, 25,
    bs08Type33Voices, bs08Type93Blends, bs08Type33Actions,
    bs08Type33Behaviors, bs08Type93Animations, bs08Type34Events,
    65, -178, 25, 30, 100,
    2, 3, 6, -3, RADIANS(2), 3,
    1500, RADIANS(20), RADIANS(70),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs09Type35Profile = {
    35, 24, 9000, 0, 2, 2, 25,
    bs09Type35Voices, bs09Type35Blends, bs09Type35Actions,
    bs09Type35Behaviors, bs08Type33Animations, bs09Type35Events,
    50, -160, 25, 30, 60,
    1.2f, 1.2f, 4.5f, -1.5f, RADIANS(1.5f), 1.2f,
    1500, RADIANS(10), RADIANS(60),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs10Type36Profile = {
    36, 25, 9000, 9, 2, 2, 25,
    bs10Type36Voices, bs10Type94Blends, bs10Type36Actions,
    bs10Type36Behaviors, bs10Type94Animations, bs10Type36Events,
    70, -200, 25, 30, 100,
    0.5f, 0.5f, 4, -1, RADIANS(1), 0.8f,
    1500, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs11Type37Profile = {
    37, 27, 9200, 16, 2, 2, 25,
    bs11Type37Voices, bs11Type37Blends, bs11Type37Actions,
    bs11Type37Behaviors, bs11Type37Animations, bs11Type37Events,
    130, -300, 25, 30, 200,
    0.5f, 3, 8.5f, -1, RADIANS(1), 0.8f,
    2500, RADIANS(45), RADIANS(65),
    2, 200, 20, 100, 0
};

DATA_SECTION ActorType bs12Type38Profile = {
    38, 28, 9000, 9, 2, 2, 25,
    bs12Type38Voices, bs12Type38Blends, bs12Type38Actions,
    bs12Type38Behaviors, bs12Type38Animations, bs09Type35Events,
    70, -200, 25, 30, 150,
    0.5f, 0.5f, 4, -1, RADIANS(1), 0.8f,
    1500, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

// Directory 39, 40
DATA_SECTION ActorType bs13Type39Profile = {
    39, 29, 1100, 12, 2, 2, 25,
    bs13Type39Voices, bs13Type39Blends, bs13Type39Actions,
    bs13Type39Behaviors, bs13Type39Animations, bs13Type39Events,
    50, -180, 25, 30, 60,
    1.2f, 1.2f, 4.2f, -1.5f, RADIANS(1.2f), 2.2f,
    1500, RADIANS(10), RADIANS(60),
    1, 150, 20, 50, 0
};

DATA_SECTION ActorType bs05Type41Profile = {
    41, 20, 9100, 32, 2, 2, 25,
    bs05Type41Voices, bs05Type30Blends, bs05Type41Actions,
    bs05Type41Behaviors, bs05Type41Animations, bs05AlternateEvents,
    50, -180, 25, 30, 120,
    1.8f, 1.8f, 5.2f, -1.8f, RADIANS(1.4f), 2,
    1500, RADIANS(10), RADIANS(60),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs16Type42Profile = {
    42, 14, 9000, 0, 2, 2, 25,
    bs16Type42Voices, bs16Type42Blends, bs16Type42Actions,
    bs16Type42Behaviors, bs16Type42Animations, bs16Events,
    70, -200, 25, 30, 200,
    1.5f, 1.5f, 6.5f, -2.5f, RADIANS(2), 1.8f,
    2500, RADIANS(35), RADIANS(75),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs17Type43Profile = {
    43, 13, 9000, 0, 2, 2, 25,
    bs17Type43Voices, bs17Type43Blends, bs17Type43Actions,
    bs17Type43Behaviors, bs17Type43Animations, bs17Events,
    70, -200, 25, 30, 180,
    1.5f, 1.5f, 6.5f, -2.5f, RADIANS(2), 0.8f,
    2500, RADIANS(35), RADIANS(75),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs19Type45Profile = {
    45, 31, 9100, 15, 2, 2, 25,
    bs19Type45Voices, bs19Type96Blends, bs19Type45Actions,
    bs19Type45Behaviors, bs19Type96Animations, bs19Type45Events,
    50, -190, 25, 30, 250,
    1.2f, 1.2f, 4.2f, -1.5f, RADIANS(1.2f), 2.2f,
    1500, RADIANS(10), RADIANS(60),
    1, 150, 20, 13, 0
};

DATA_SECTION ActorType em00Type46Profile = {
    46, 32, 1100, 15, 2, 2, 25,
    em00Type46Voices, em00Type46Blends, em00Type46Actions,
    em00Type46Behaviors, em00Type46Animations, em00Type46Events,
    50, -175, 25, 30, 35,
    1.2f, 1.2f, 4, -2, RADIANS(1.5f), 2,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 20, 50, 1
};

DATA_SECTION ActorType em00Type47Profile = {
    47, 32, 1200, 24, 2, 2, 25,
    em00Type46Voices, em00Type47Blends, em00Type47Actions,
    em00Type47Behaviors, em00Type47Animations, em00Type47Events,
    50, -175, 25, 30, 30,
    1.2f, 1.2f, 4, -4, RADIANS(2), 1.5f,
    1800, RADIANS(20), RADIANS(70),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em00Type48Profile = {
    48, 32, 1300, 17, 2, 2, 25,
    em00Type46Voices, em00Type48Blends, em00Type48Actions,
    em00Type48Behaviors, em00Type48Animations, em00Type48Events,
    50, -175, 25, 30, 35,
    1, 1, 4, -3.5f, RADIANS(1), 2,
    1800, RADIANS(12), RADIANS(70),
    0, 100, 20, 50, 2
};

DATA_SECTION ActorType em01Type49Profile = {
    49, 35, 1100, 15, 2, 2, 25,
    em01Type49Voices, em00Type46Blends, em00Type46Actions,
    em00Type46Behaviors, em00Type46Animations, em00Type46Events,
    50, -175, 25, 30, 45,
    1.2f, 1.2f, 4, -2, RADIANS(1.5f), 1.5f,
    1500, RADIANS(10), RADIANS(60),
    1, 100, 20, 50, 1
};

DATA_SECTION ActorType em01Type50Profile = {
    50, 35, 1100, 24, 2, 2, 25,
    em01Type49Voices, em00Type47Blends, em00Type47Actions,
    em00Type47Behaviors, em00Type47Animations, em00Type47Events,
    50, -175, 25, 30, 40,
    1.2f, 1.2f, 4, -2, RADIANS(1), 1.5f,
    1800, RADIANS(20), RADIANS(70),
    1, 100, 20, 50, 2
};

DATA_SECTION ActorType em01Type51Profile = {
    51, 35, 1100, 17, 2, 2, 25,
    em01Type49Voices, em00Type48Blends, em00Type48Actions,
    em00Type48Behaviors, em00Type48Animations, em00Type48Events,
    50, -175, 25, 30, 40,
    1.2f, 1.2f, 4, -2, RADIANS(1), 1.5f,
    1800, RADIANS(15), RADIANS(70),
    1, 100, 20, 50, 0
};

DATA_SECTION ActorType em02Type52Profile = {
    52, 36, 1100, 9, 2, 2, 25,
    em02Type52Voices, em02Type52Blends, em02Type52Actions,
    em02Type52Behaviors, em02Type52Animations, bs09Type35Events,
    50, -174, 25, 30, 45,
    1.5f, 1.5f, 7, -2, RADIANS(2), 1.5f,
    1500, RADIANS(15), RADIANS(60),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em02Type53Profile = {
    53, 36, 1400, 19, 2, 2, 25,
    em02Type52Voices, em02Type53Blends, em02Type53Actions,
    em02Type53Behaviors, em02Type53Animations, em02Type53Events,
    50, -174, 25, 30, 50,
    1.5f, 1.5f, 6.5f, -2, RADIANS(2), 1.5f,
    1500, RADIANS(15), RADIANS(60),
    0, 100, 20, 50, 2
};

DATA_SECTION ActorType em03Type54Profile = {
    54, 37, 1100, 28, 2, 2, 25,
    em03Type54Voices, em03Type54Blends, em03Type54Actions,
    em03Type54Behaviors, em03Type54Animations, em03Type54Events,
    50, -164, 25, 30, 40,
    1.6f, 1.6f, 7.2f, -1.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em04Type55Profile = {
    55, 39, 1100, 9, 2, 2, 25,
    em04Type55Voices, em04Type98Blends, em04Type55Actions,
    em04Type55Behaviors, em04Type98Animations, em04Type55Events,
    50, -170, 25, 30, 80,
    1.5f, 1.5f, 8, -2, RADIANS(2), 1.5f,
    1600, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em04Type56Profile = {
    56, 39, 1400, 19, 2, 2, 25,
    em04Type55Voices, em04Type99Blends, em04Type56Actions,
    em04Type56Behaviors, em04Type99Animations, em04Type56Events,
    50, -170, 25, 30, 80,
    1.5f, 1.5f, 8, -2, RADIANS(2), 1.5f,
    1600, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 2
};

DATA_SECTION ActorType em05Type57Profile = {
    57, 40, 3100, 29, 2, 2, 25,
    em05Type57Voices, em05Type57Blends, em05Type57Actions,
    em05Type57Behaviors, em05Type57Animations, em05Type57Events,
    50, -170, 25, 30, 60,
    1.2f, 1.2f, 4, -2, RADIANS(1.5f), 2,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em05Type58Profile = {
    58, 40, 3200, 24, 2, 2, 25,
    em05Type57Voices, em05Type57Blends, em05Type58Actions,
    em05Type58Behaviors, em05Type58Animations, em00Type47Events,
    50, -170, 25, 30, 50,
    1.2f, 1.2f, 4, -2, RADIANS(1.5f), 2,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

// Directory 59
DATA_SECTION ActorType em05Type59Profile = {
    58, 40, 3300, 17, 2, 2, 25,
    em05Type57Voices, em05Type59Blends, em05Type57Actions,
    em05Type57Behaviors, em05Type57Animations, em05Type57Events,
    50, -170, 25, 30, 60,
    1.2f, 1.2f, 4, -2, RADIANS(1.5f), 2,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em06Type60Profile = {
    60, 41, 3400, 0, 2, 2, 25,
    em06Type60Voices, em06Type60Blends, em06Type60Actions,
    em06Type60Behaviors, em06Type60Animations, em06Type60Events,
    30, -30, 25, 30, 20,
    1.6f, 1.6f, 5, -2.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em07Type61Profile = {
    61, 42, 3000, 0, 2, 2, 25,
    em07Type61Voices, em07Type61Blends, em07Type61Actions,
    em07Type61Behaviors, em07Type61Animations, bs09Type35Events,
    50, -170, 25, 30, 50,
    0.5f, 0.5f, 4, -2, RADIANS(1.5f), 2.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em08Type62Profile = {
    62, 43, 1100, 29, 2, 2, 25,
    em08Type62Voices, em08Type100Blends, em08Type62Actions,
    em08Type62Behaviors, em08Type100Animations, em08Type62Events,
    50, -130, 25, 30, 60,
    1.5f, 1.5f, 6, -4, RADIANS(2), 2.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em09Type63Profile = {
    63, 44, 1000, 0, 2, 2, 25,
    em09Type63Voices, em09Type63Blends, em09Type63Actions,
    em09Type63Behaviors, em09Type63Animations, em09Type63Events,
    50, -164, 25, 30, 50,
    1.6f, 1.6f, 7.2f, -4, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em10Type64Profile = {
    64, 45, 1000, 0, 2, 2, 25,
    em10Type64Voices, em10Type64Blends, em10Type64Actions,
    em10Type64Behaviors, em10Type64Animations, em10Type64Events,
    50, -174, 25, 30, 90,
    1.5f, 1.5f, 6.5f, -2, RADIANS(2), 1.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em11Type65Profile = {
    65, 46, 1300, 21, 2, 2, 25,
    em11Type65Voices, em11Type65Blends, em11Type65Actions,
    em11Type65Behaviors, em11Type65Animations, em00Type48Events,
    50, -174, 25, 30, 65,
    1.5f, 1.5f, 7, -2, RADIANS(2), 1.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em11Type66Profile = {
    66, 46, 1200, 22, 2, 2, 25,
    em11Type65Voices, em11Type66Blends, em11Type66Actions,
    em11Type66Behaviors, em11Type66Animations, em00Type47Events,
    50, -174, 25, 30, 60,
    1.5f, 1.5f, 7, -2, RADIANS(2), 1.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em12Type67Profile = {
    67, 47, 5100, 0, 0, 0, 0,
    npc07Type10Voices, em12Type10Blends, npc07Type10Actions,
    npc07Type10Behaviors, em12Type10Animations, npc07Type10Events,
    70, -100, 25, 30, 5,
    1.5f, 1.5f, 9.2f, -1, RADIANS(1), 1,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em13Type68Profile = {
    68, 48, 5100, 0, 0, 0, 0,
    npc07Type10Voices, em12Type10Blends, em13Type68Actions,
    em13Type68Behaviors, em12Type10Animations, npc07Type10Events,
    70, -90, 25, 30, 10,
    1.5f, 1.5f, 9.5f, -1, RADIANS(1.5f), 0.25f,
    1600, RADIANS(12), RADIANS(60),
    0, 100, 20, 50, 0
};

// Directory 69
DATA_SECTION ActorType em14Type69Profile = {
    67, 49, 5100, 0, 0, 0, 0,
    npc07Type10Voices, em12Type10Blends, npc07Type10Actions,
    npc07Type10Behaviors, em12Type10Animations, npc07Type10Events,
    70, -90, 25, 30, 10,
    1.5f, 1.5f, 10, -1, RADIANS(1.8f), 0.25f,
    1700, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em15Type70Profile = {
    70, 50, 5100, 0, 0, 0, 0,
    em15Type70Voices, em15Type70Blends, em15Type70Actions,
    em15Type70Behaviors, em15Type70Animations, npc07Type10Events,
    100, -90, 25, 30, 200,
    2.5f, 2.5f, 7.5f, -2.5f, RADIANS(2), 1,
    2500, RADIANS(35), RADIANS(80),
    1, 100, 20, 10, 0
};

DATA_SECTION ActorType em28Type71Profile = {
    71, 52, 1100, 28, 2, 2, 25,
    em28Type71Voices, em28Type101Blends, em28Type71Actions,
    em28Type71Behaviors, em28Type101Animations, em28Type71Events,
    50, -164, 25, 30, 90,
    1.6f, 1.6f, 7.2f, -1.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em17Type72Profile = {
    72, 53, 3000, 0, 2, 2, 25,
    em07Type61Voices, em17Type72Blends, em17Type72Actions,
    em17Type72Behaviors, em17Type72Animations, bs09Type35Events,
    50, -170, 25, 30, 120,
    0.5f, 0.5f, 4, -2, RADIANS(1.5f), 2.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em18Type73Profile = {
    73, 54, 1100, 15, 2, 2, 25,
    em18Type73Voices, em18Type73Blends, em18Type73Actions,
    em18Type73Behaviors, em18Type73Animations, em18Type73Events,
    50, -175, 25, 30, 100,
    1.2f, 1.2f, 4, -2, RADIANS(1.5f), 1.5f,
    1500, RADIANS(10), RADIANS(60),
    1, 100, 20, 50, 0
};

DATA_SECTION ActorType em18Type74Profile = {
    74, 54, 1200, 24, 2, 2, 25,
    em18Type73Voices, em18Type74Blends, em18Type74Actions,
    em18Type74Behaviors, em18Type74Animations, em18Type74Events,
    50, -175, 25, 30, 80,
    1.2f, 1.2f, 4, -2, RADIANS(1), 1.5f,
    1800, RADIANS(20), RADIANS(70),
    1, 100, 20, 50, 0
};

DATA_SECTION ActorType em18Type75Profile = {
    75, 54, 1300, 17, 2, 2, 25,
    em18Type73Voices, em18Type75Blends, em18Type75Actions,
    em18Type75Behaviors, em18Type75Animations, em18Type75Events,
    50, -175, 25, 30, 80,
    1.2f, 1.2f, 4, -2, RADIANS(1), 1.5f,
    1800, RADIANS(20), RADIANS(70),
    1, 100, 20, 50, 0
};

// Directory 76
DATA_SECTION ActorType em19Type76Profile = {
    60, 55, 3400, 0, 2, 2, 25,
    em06Type60Voices, em06Type60Blends, em06Type60Actions,
    em06Type60Behaviors, em06Type60Animations, em06Type60Events,
    30, -30, 25, 30, 20,
    1.6f, 1.6f, 5, -2.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

// Directory 77
DATA_SECTION ActorType em20Type77Profile = {
    60, 56, 3400, 0, 2, 2, 25,
    em06Type60Voices, em06Type60Blends, em06Type60Actions,
    em06Type60Behaviors, em06Type60Animations, em06Type60Events,
    30, -30, 25, 30, 20,
    1.6f, 1.6f, 5, -2.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

// Directory 78
DATA_SECTION ActorType em21Type78Profile = {
    60, 57, 3400, 0, 2, 2, 25,
    em06Type60Voices, em06Type60Blends, em06Type60Actions,
    em06Type60Behaviors, em06Type60Animations, em06Type60Events,
    30, -30, 25, 30, 20,
    1.6f, 1.6f, 5, -2.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em22Type79Profile = {
    79, 58, 5100, 0, 0, 0, 0,
    em22Type79Voices, em22Type79Blends, em22Type79Actions,
    em22Type79Behaviors, em22Type79Animations, npc07Type10Events,
    100, -90, 25, 30, 300,
    1.5f, 1.5f, 9.5f, -1, RADIANS(1.5f), 0.25f,
    1600, RADIANS(12), RADIANS(60),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em23Type80Profile = {
    80, 59, 1000, 0, 2, 2, 25,
    em23Type80Voices, em23Type102Blends, em23Type80Actions,
    em23Type80Behaviors, em23Type102Animations, em10Type64Events,
    50, -164, 25, 30, 80,
    1.6f, 1.6f, 6.2f, -1.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em24Type81Profile = {
    81, 61, 1100, 31, 2, 2, 24,
    em24Type81Voices, em24Type81Blends, em24Type81Actions,
    em24Type81Behaviors, em24Type81Animations, em24Type81Events,
    50, -164, 24, 30, 60,
    1.6f, 1.6f, 7.2f, -1.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em25Type82Profile = {
    82, 62, 1100, 0, 2, 2, 25,
    em25Type82Voices, em25Type82Blends, em25Type82Actions,
    em25Type82Behaviors, em25Type82Animations, em00Type47Events,
    50, -164, 25, 30, 55,
    1.6f, 1.6f, 7.2f, -1.8f, RADIANS(2.2f), 1.6f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType pl20Type83Profile = {
    83, 3, 9100, 9, 2, 2, 25,
    pl20Type83Voices, pl20Type83Blends, pl20Type83Actions,
    pl20Type83Behaviors, bs12Type38Animations, pl20Type83Events,
    70, -200, 25, 30, 100,
    3.5f, 3.5f, 6.5f, -2, RADIANS(2.5f), 3.5f,
    2500, RADIANS(35), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType pl01Type84Profile = {
    84, 7, 9100, 20, 0, 0, 25,
    pl01Type84Voices, pl01Type84Blends, pl01Type84Actions,
    pl01Type84Behaviors, pl01Type84Animations, pl01Type84Events,
    45, -165, 25, 30, 100,
    3.5f, 3.5f, 7, -2, RADIANS(1.5f), 3.5f,
    2500, RADIANS(35), RADIANS(65),
    0, 100, 0, 50, 0
};

DATA_SECTION ActorType pl02Type85Profile = {
    85, 11, 9100, 3, 0, 0, 25,
    pl02Type85Voices, pl02Type85Blends, pl02Type85Actions,
    pl02Type85Behaviors, pl02Type85Animations, pl02Type85Events,
    45, -165, 25, 30, 100,
    3.5f, 3.5f, 6, -2, RADIANS(1.5f), 3.5f,
    2500, RADIANS(35), RADIANS(65),
    0, 100, 0, 50, 0
};

DATA_SECTION ActorType bs01Type86Profile = {
    86, 15, 1, 30, 2, 2, 25,
    bs01Type86Voices, bs01Type86Blends, bs01Type86Actions,
    bs01Type24Behaviors, bs01Type86Animations, bs01Events,
    50, -170, 25, 30, 250,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    2500, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs02Type87Profile = {
    87, 17, 1, 0, 2, 2, 25,
    bs02Type87Voices, bs02Type87Blends, bs02Type87Actions,
    bs20Type25Behaviors, bs02Type87Animations, bs02Events,
    50, -170, 25, 30, 250,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 200, 40, 50, 0
};

DATA_SECTION ActorType bs03Type88Profile = {
    88, 18, 9200, 10, 2, 2, 25,
    rikimaruVoices, bs03Type28Blends, bs03Type88Actions,
    bs03Type28Behaviors, bs03Type28Animations, bs03Events,
    90, -310, 25, 30, 200,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    2500, RADIANS(20), RADIANS(70),
    2, 200, 40, 30, 0
};

DATA_SECTION ActorType bs04Type89Profile = {
    89, 19, 9000, 0, 2, 2, 25,
    rikimaruVoices, bs04Type29Blends, bs04Type89Actions,
    bs04Type29Behaviors, bs04Type29Animations, bs04Events,
    70, -250, 25, 30, 200,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(15), RADIANS(65),
    1, 200, 20, 25, 0
};

DATA_SECTION ActorType bs05Type90Profile = {
    90, 20, 1, 32, 2, 2, 25,
    bs05Type90Voices, bs05Type90Blends, bs05Type90Actions,
    bs05Type30Behaviors, bs05Type90Animations, bs05Events,
    50, -180, 25, 30, 100,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(10), RADIANS(60),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs06Type91Profile = {
    91, 21, 1, 0, 2, 2, 25,
    bs06Type91Voices, bs06Type91Blends, bs06Type91Actions,
    bs06Type31Behaviors, bs06Type91Animations, bs06Type31Events,
    45, -165, 25, 30, 60,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    3000, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs18Type92Profile = {
    92, 30, 1, 14, 2, 2, 25,
    bs18Type92Voices, bs18Type92Blends, bs18Type92Actions,
    bs18Type32Behaviors, bs18Type92Animations, bs18Type32Events,
    50, -170, 25, 30, 160,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1600, RADIANS(20), RADIANS(70),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs08Type93Profile = {
    93, 23, 1, 9, 2, 2, 25,
    bs08Type93Voices, bs08Type93Blends, bs08Type93Actions,
    bs08Type33Behaviors, bs08Type93Animations, bs08Type34Events,
    50, -170, 25, 30, 200,
    3, 3, 6, 3, RADIANS(20), 3,
    1500, RADIANS(20), RADIANS(70),
    1, 200, 20, 50, 0
};

DATA_SECTION ActorType bs10Type94Profile = {
    94, 25, 1, 9, 2, 2, 25,
    bs10Type94Voices, bs10Type94Blends, bs10Type94Actions,
    bs10Type36Behaviors, bs10Type94Animations, bs10Type36Events,
    50, -170, 25, 30, 200,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType em14Type95Profile = {
    95, 49, 1, 20, 0, 0, 0,
    rikimaruVoices, ayameBlends, ayameActions,
    ayameBehaviors, ayameAnimations, ayameFrameEvents,
    45, -120, 25, 30, 100,
    3.5f, 3.5f, 6, 3.5f, RADIANS(20), 3.5f,
    1700, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType bs19Type96Profile = {
    96, 31, 1, 15, 2, 2, 25,
    bs19Type96Voices, bs19Type96Blends, bs19Type96Actions,
    bs19Type45Behaviors, bs19Type96Animations, bs19Type45Events,
    50, -170, 25, 30, 70,
    3.5f, 3.5f, 4.2f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(10), RADIANS(60),
    1, 150, 20, 13, 0
};

DATA_SECTION ActorType em04Type98Profile = {
    98, 39, 1, 9, 2, 2, 25,
    rikimaruVoices, em04Type98Blends, em04Type98Actions,
    em04Type55Behaviors, em04Type98Animations, em04Type55Events,
    50, -174, 25, 30, 80,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1600, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em04Type99Profile = {
    99, 39, 1, 19, 2, 2, 25,
    rikimaruVoices, em04Type99Blends, em04Type99Actions,
    em04Type56Behaviors, em04Type99Animations, em04Type56Events,
    50, -174, 25, 30, 80,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1600, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 2
};

DATA_SECTION ActorType em08Type100Profile = {
    100, 43, 1, 29, 2, 2, 25,
    rikimaruVoices, em08Type100Blends, em08Type100Actions,
    em08Type62Behaviors, em08Type100Animations, em08Type62Events,
    50, -130, 0, 30, 60,
    3.5f, 3.5f, 5.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 0, 50, 0
};

DATA_SECTION ActorType em28Type101Profile = {
    101, 52, 1, 28, 2, 2, 25,
    rikimaruVoices, em28Type101Blends, em28Type101Actions,
    em28Type71Behaviors, em28Type101Animations, em28Type71Events,
    50, -164, 25, 30, 55,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em23Type102Profile = {
    102, 59, 1, 0, 2, 2, 25,
    rikimaruVoices, em23Type102Blends, em23Type102Actions,
    em23Type80Behaviors, em23Type102Animations, em10Type64Events,
    50, -170, 25, 30, 80,
    3.5f, 3.5f, 6.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(15), RADIANS(65),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType npc07Type103Profile = {
    103, 71, 1, 1, 0, 0, 25,
    rikimaruVoices, rikimaruBlends, rikimaruActions,
    rikimaruBehaviors, rikimaruAnimations, rikimaruFrameEvents,
    50, -120, 25, 30, 100,
    3.5f, 3.5f, 5.5f, 3.5f, RADIANS(20), 3.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 0, 50, 0
};

DATA_SECTION ActorType bs21Type104Profile = {
    104, 102, 1, 34, 2, 3, 25,
    bs21Type104Voices, bs21Type104Blends, bs21Type104Actions,
    bs21Type104Behaviors, bs21Type104Animations, bs21Type104Events,
    50, -168, 25, 30, 120,
    3, 3, 7, 2.5f, RADIANS(20), 3,
    1600, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs22Type105Profile = {
    105, 103, 1, 15, 2, 4, 25,
    bs22Type105Voices, bs22Type105Blends, bs22Type105Actions,
    bs22Type105Behaviors, bs22Type105Animations, bs22Type105Events,
    50, -175, 25, 30, 150,
    2.5f, 2.5f, 6.5f, 2.5f, RADIANS(20), 2.5f,
    1600, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs21Type106Profile = {
    106, 102, 9000, 34, 2, 3, 25,
    bs21Type106Voices, bs21Type104Blends, bs21Type106Actions,
    bs21Type104Behaviors, bs21Type104Animations, bs21Type104Events,
    45, -168, 25, 30, 120,
    3, 3, 7, -2.5f, RADIANS(2), 3,
    1600, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType bs22Type107Profile = {
    107, 103, 9000, 15, 2, 4, 25,
    bs22Type107Voices, bs22Type105Blends, bs22Type107Actions,
    bs22Type105Behaviors, bs22Type105Animations, bs22Type105Events,
    50, -175, 25, 30, 150,
    2.5f, 2.5f, 6.5f, -2.5f, RADIANS(2), 2.5f,
    1600, RADIANS(15), RADIANS(65),
    0, 200, 20, 50, 0
};

DATA_SECTION ActorType em29Type108Profile = {
    108, 104, 1100, 15, 2, 2, 25,
    em29Type108Voices, em29Type108Blends, em29Type108Actions,
    em29Type108Behaviors, em29Type108Animations, em29Type108Events,
    50, -175, 25, 30, 50,
    1.2f, 1.2f, 4, -2, RADIANS(1.5f), 1.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em29Type109Profile = {
    109, 104, 1200, 24, 2, 2, 25,
    em29Type108Voices, em00Type47Blends, em00Type47Actions,
    em29Type109Behaviors, em00Type47Animations, em00Type47Events,
    50, -175, 25, 30, 40,
    1.2f, 1.2f, 4, -2, RADIANS(1), 1.5f,
    1800, RADIANS(20), RADIANS(70),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em29Type110Profile = {
    110, 104, 1300, 17, 2, 2, 25,
    em29Type108Voices, em00Type48Blends, em00Type48Actions,
    em29Type110Behaviors, em00Type48Animations, em00Type48Events,
    50, -175, 25, 30, 45,
    1.2f, 1.2f, 4, -2, RADIANS(1), 1.5f,
    1800, RADIANS(15), RADIANS(70),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType em30Type111Profile = {
    111, 105, 1100, 12, 2, 2, 25,
    em30Type111Voices, em30Type111Blends, em30Type111Actions,
    em30Type111Behaviors, em30Type111Animations, em30Type111Events,
    50, -180, 25, 30, 70,
    1.2f, 1.2f, 4.2f, -1.5f, RADIANS(1.2f), 2.2f,
    1500, RADIANS(15), RADIANS(60),
    0, 100, 20, 50, 0
};

DATA_SECTION ActorType npc18Type112Profile = {
    112, 106, 500, 0, 0, 0, 0,
    npc01Type4Voices, civilianType4Blends, npc01Type4Actions,
    npc01Type4Behaviors, civilianType4Animations, npc01Type4Events,
    45, -162, 25, 30, 20,
    1.2f, 1.2f, 2.5f, -1, RADIANS(2), 1,
    1300, RADIANS(10), RADIANS(60),
    0, 0, 20, 0, 0
};

// Additional player record outside the directory.
DATA_SECTION ActorType alternateRikimaruProfile = {
    83, 2, 1100, 1, 0, 0, 25,
    em02Type52Voices, rikimaruBlends, em02Type52Actions,
    rikimaruBehaviors, rikimaruAnimations, bs09Type35Events,
    50, -180, 25, 30, 100,
    2, 2, 5.5f, -2, RADIANS(1.5f), 1.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 0, 50, 0
};

// Additional player record outside the directory.
DATA_SECTION ActorType alternateAyameProfile = {
    84, 6, 1100, 20, 0, 0, 25,
    em02Type52Voices, ayameBlends, em02Type52Actions,
    ayameBehaviors, ayameAlternateAnimations, bs09Type35Events,
    50, -165, 25, 30, 100,
    2, 2, 6, -2, RADIANS(1.5f), 1.5f,
    1500, RADIANS(10), RADIANS(60),
    0, 100, 0, 50, 0
};

DATA_SECTION ActorType *actorTypes[] = {
    /*   0 */ &rikimaruProfile, &ayameProfile, &tesshuProfile,
    /*   3 */ &npc00Type3Profile, &npc01Type4Profile, &npc02Type5Profile,
    /*   6 */ &npc03Type6Profile, &npc04Type7Profile, &npc05Type8Profile,
    /*   9 */ &npc06Type9Profile, &npc07Type10Profile, &npc08Type11Profile,
    /*  12 */ &npc06Type9Profile, &npc06Type9Profile, &npc06Type9Profile,
    /*  15 */ &npc06Type9Profile, &npc06Type9Profile, &civilianType17Profile,
    /*  18 */ &npc13Type18Profile, &npc14Type19Profile, &npc15Type20Profile,
    /*  21 */ &npc16Type21Profile, &npc17Type22Profile, &bs00Type23Profile,
    /*  24 */ &bs01Type24Profile, &bs20Type25Profile, &bs02Type26Profile,
    /*  27 */ &bs02Type27Profile, &bs03Type28Profile, &bs04Type29Profile,
    /*  30 */ &bs05Type30Profile, &bs06Type31Profile, &bs18Type32Profile,
    /*  33 */ &bs08Type33Profile, &bs08Type34Profile, &bs09Type35Profile,
    /*  36 */ &bs10Type36Profile, &bs11Type37Profile, &bs12Type38Profile,
    /*  39 */ &bs13Type39Profile, &bs13Type39Profile, &bs05Type41Profile,
    /*  42 */ &bs16Type42Profile, &bs17Type43Profile, &bs18Type32Profile,
    /*  45 */ &bs19Type45Profile, &em00Type46Profile, &em00Type47Profile,
    /*  48 */ &em00Type48Profile, &em01Type49Profile, &em01Type50Profile,
    /*  51 */ &em01Type51Profile, &em02Type52Profile, &em02Type53Profile,
    /*  54 */ &em03Type54Profile, &em04Type55Profile, &em04Type56Profile,
    /*  57 */ &em05Type57Profile, &em05Type58Profile, &em05Type59Profile,
    /*  60 */ &em06Type60Profile, &em07Type61Profile, &em08Type62Profile,
    /*  63 */ &em09Type63Profile, &em10Type64Profile, &em11Type65Profile,
    /*  66 */ &em11Type66Profile, &em12Type67Profile, &em13Type68Profile,
    /*  69 */ &em14Type69Profile, &em15Type70Profile, &em28Type71Profile,
    /*  72 */ &em17Type72Profile, &em18Type73Profile, &em18Type74Profile,
    /*  75 */ &em18Type75Profile, &em19Type76Profile, &em20Type77Profile,
    /*  78 */ &em21Type78Profile, &em22Type79Profile, &em23Type80Profile,
    /*  81 */ &em24Type81Profile, &em25Type82Profile, &pl20Type83Profile,
    /*  84 */ &pl01Type84Profile, &pl02Type85Profile, &bs01Type86Profile,
    /*  87 */ &bs02Type87Profile, &bs03Type88Profile, &bs04Type89Profile,
    /*  90 */ &bs05Type90Profile, &bs06Type91Profile, &bs18Type92Profile,
    /*  93 */ &bs08Type93Profile, &bs10Type94Profile, &em14Type95Profile,
    /*  96 */ &bs19Type96Profile, &rikimaruProfile, &em04Type98Profile,
    /*  99 */ &em04Type99Profile, &em08Type100Profile, &em28Type101Profile,
    /* 102 */ &em23Type102Profile, &npc07Type103Profile, &bs21Type104Profile,
    /* 105 */ &bs22Type105Profile, &bs21Type106Profile, &bs22Type107Profile,
    /* 108 */ &em29Type108Profile, &em29Type109Profile, &em29Type110Profile,
    /* 111 */ &em30Type111Profile, &npc18Type112Profile,
    0
};
