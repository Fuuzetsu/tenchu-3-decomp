#include "result_art.h"
#include "linkage.h"

// Each group is packed without internal alignment. Six pages of common
// art precede the backdrop and portrait. Offsets are relative to the
// beginning of the group, even for pages reused in many scenes.
#define NO_ENTRY {~0u, ~0u, ~0u, 0}
#define NO_SCENE { NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, \
                   NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, \
                   NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY, NO_ENTRY }

enum { JapanesePagesBytes = 255600 };
#define JapanesePages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 37216, 66688, 0}, {110192, 61792, 263296, 0}, \
    {171984, 57680, 287872, 0}, {229664, 25936, 66688, 0}

enum { JapaneseTesshuPagesBytes = 260992 };
#define JapaneseTesshuPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 37216, 66688, 0}, {110192, 61792, 263296, 0}, \
    {171984, 63072, 287872, 0}, {235056, 25936, 66688, 0}

enum { EnglishPagesBytes = 266448 };
#define EnglishPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 35088, 66688, 0}, {108064, 74192, 263296, 0}, \
    {182256, 56624, 287872, 0}, {238880, 27568, 66688, 0}

enum { EnglishTesshuPagesBytes = 276688 };
#define EnglishTesshuPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 35088, 66688, 0}, {108064, 74192, 263296, 0}, \
    {182256, 66864, 287872, 0}, {249120, 27568, 66688, 0}

enum { FrenchPagesBytes = 277392 };
#define FrenchPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 37664, 66688, 0}, {110640, 74816, 263296, 0}, \
    {185456, 58224, 287872, 0}, {243680, 33712, 66688, 0}

enum { FrenchTesshuPagesBytes = 282800 };
#define FrenchTesshuPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 37664, 66688, 0}, {110640, 74816, 263296, 0}, \
    {185456, 63632, 287872, 0}, {249088, 33712, 66688, 0}

enum { GermanPagesBytes = 277200 };
#define GermanPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 36928, 66688, 0}, {109904, 71520, 263296, 0}, \
    {181424, 62960, 287872, 0}, {244384, 32816, 66688, 0}

enum { GermanTesshuPagesBytes = 291104 };
#define GermanTesshuPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 36928, 66688, 0}, {109904, 71520, 263296, 0}, \
    {181424, 76864, 287872, 0}, {258288, 32816, 66688, 0}

enum { SpanishPagesBytes = 279872 };
#define SpanishPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 39456, 66688, 0}, {112432, 74496, 263296, 0}, \
    {186928, 59536, 287872, 0}, {246464, 33408, 66688, 0}

enum { SpanishTesshuPagesBytes = 288976 };
#define SpanishTesshuPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 39456, 66688, 0}, {112432, 74496, 263296, 0}, \
    {186928, 68640, 287872, 0}, {255568, 33408, 66688, 0}

enum { ItalianPagesBytes = 274560 };
#define ItalianPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 38000, 66688, 0}, {110976, 75040, 263296, 0}, \
    {186016, 57520, 287872, 0}, {243536, 31024, 66688, 0}

enum { ItalianTesshuPagesBytes = 291424 };
#define ItalianTesshuPages \
    {0, 36656, 66688, 0}, {36656, 36320, 66688, 0}, \
    {72976, 38000, 66688, 0}, {110976, 75040, 263296, 0}, \
    {186016, 74384, 287872, 0}, {260400, 31024, 66688, 0}

// Eight tiles per stage. Two backgrounds have a second version for Ayame or Tesshu.
enum { Stage00Bytes = 350992 };
#define Stage00(base) \
    {base + 0, 41088, 66688, 0}, {base + 41088, 43824, 66688, 0}, \
    {base + 84912, 48960, 66688, 0}, {base + 133872, 59840, 66688, 0}, \
    {base + 193712, 59024, 66688, 0}, {base + 252736, 28752, 66688, 0}, \
    {base + 281488, 44464, 66688, 0}, {base + 325952, 25040, 66688, 0}

enum { Stage01Bytes = 335824 };
#define Stage01(base) \
    {base + 0, 54816, 66688, 0}, {base + 54816, 53840, 66688, 0}, \
    {base + 108656, 53296, 66688, 0}, {base + 161952, 41808, 66688, 0}, \
    {base + 203760, 41312, 66688, 0}, {base + 245072, 35600, 66688, 0}, \
    {base + 280672, 34976, 66688, 0}, {base + 315648, 20176, 66688, 0}

enum { Stage02Bytes = 313184 };
#define Stage02(base) \
    {base + 0, 33008, 66688, 0}, {base + 33008, 50880, 66688, 0}, \
    {base + 83888, 51776, 66688, 0}, {base + 135664, 54032, 66688, 0}, \
    {base + 189696, 25120, 66688, 0}, {base + 214816, 38080, 66688, 0}, \
    {base + 252896, 41088, 66688, 0}, {base + 293984, 19200, 66688, 0}

enum { Stage03Bytes = 315184 };
#define Stage03(base) \
    {base + 0, 34528, 66688, 0}, {base + 34528, 38224, 66688, 0}, \
    {base + 72752, 34128, 66688, 0}, {base + 106880, 45472, 66688, 0}, \
    {base + 152352, 44912, 66688, 0}, {base + 197264, 48336, 66688, 0}, \
    {base + 245600, 42880, 66688, 0}, {base + 288480, 26704, 66688, 0}

enum { Stage04Bytes = 325824 };
#define Stage04(base) \
    {base + 0, 34672, 66688, 0}, {base + 34672, 36976, 66688, 0}, \
    {base + 71648, 39952, 66688, 0}, {base + 111600, 38144, 66688, 0}, \
    {base + 149744, 48992, 66688, 0}, {base + 198736, 47824, 66688, 0}, \
    {base + 246560, 44976, 66688, 0}, {base + 291536, 34288, 66688, 0}

enum { Stage05Bytes = 265584 };
#define Stage05(base) \
    {base + 0, 35040, 66688, 0}, {base + 35040, 37968, 66688, 0}, \
    {base + 73008, 31440, 66688, 0}, {base + 104448, 31920, 66688, 0}, \
    {base + 136368, 29648, 66688, 0}, {base + 166016, 38192, 66688, 0}, \
    {base + 204208, 40384, 66688, 0}, {base + 244592, 20992, 66688, 0}

enum { Stage06Bytes = 354480 };
#define Stage06(base) \
    {base + 0, 63440, 66688, 0}, {base + 63440, 64432, 66688, 0}, \
    {base + 127872, 51424, 66688, 0}, {base + 179296, 36224, 66688, 0}, \
    {base + 215520, 31840, 66688, 0}, {base + 247360, 44912, 66688, 0}, \
    {base + 292272, 39760, 66688, 0}, {base + 332032, 22448, 66688, 0}

enum { Stage07Bytes = 276368 };
#define Stage07(base) \
    {base + 0, 42160, 66688, 0}, {base + 42160, 48864, 66688, 0}, \
    {base + 91024, 54384, 66688, 0}, {base + 145408, 45104, 66688, 0}, \
    {base + 190512, 26480, 66688, 0}, {base + 216992, 14288, 66688, 0}, \
    {base + 231280, 25616, 66688, 0}, {base + 256896, 19472, 66688, 0}

enum { Stage08Bytes = 284240 };
#define Stage08(base) \
    {base + 0, 25312, 66688, 0}, {base + 25312, 41024, 66688, 0}, \
    {base + 66336, 41280, 66688, 0}, {base + 107616, 50032, 66688, 0}, \
    {base + 157648, 27392, 66688, 0}, {base + 185040, 36880, 66688, 0}, \
    {base + 221920, 41632, 66688, 0}, {base + 263552, 20688, 66688, 0}

enum { Stage09Bytes = 387616 };
#define Stage09(base) \
    {base + 0, 59072, 66688, 0}, {base + 59072, 62736, 66688, 0}, \
    {base + 121808, 55136, 66688, 0}, {base + 176944, 52768, 66688, 0}, \
    {base + 229712, 31872, 66688, 0}, {base + 261584, 50256, 66688, 0}, \
    {base + 311840, 49424, 66688, 0}, {base + 361264, 26352, 66688, 0}

enum { Stage17Bytes = 333104 };
#define Stage17(base) \
    {base + 0, 52224, 66688, 0}, {base + 52224, 52000, 66688, 0}, \
    {base + 104224, 46752, 66688, 0}, {base + 150976, 37504, 66688, 0}, \
    {base + 188480, 39680, 66688, 0}, {base + 228160, 44352, 66688, 0}, \
    {base + 272512, 40240, 66688, 0}, {base + 312752, 20352, 66688, 0}

enum { AlternateStage05Bytes = 401072 };
#define AlternateStage05(base) \
    {base + 0, 37840, 66688, 0}, {base + 37840, 45808, 66688, 0}, \
    {base + 83648, 62480, 66688, 0}, {base + 146128, 66192, 66688, 0}, \
    {base + 212320, 59760, 66688, 0}, {base + 272080, 46160, 66688, 0}, \
    {base + 318240, 51696, 66688, 0}, {base + 369936, 31136, 66688, 0}

enum { AlternateStage07Bytes = 290096 };
#define AlternateStage07(base) \
    {base + 0, 50016, 66688, 0}, {base + 50016, 46784, 66688, 0}, \
    {base + 96800, 52784, 66688, 0}, {base + 149584, 38688, 66688, 0}, \
    {base + 188272, 17600, 66688, 0}, {base + 205872, 30368, 66688, 0}, \
    {base + 236240, 37968, 66688, 0}, {base + 274208, 15888, 66688, 0}

#define RikimaruPortrait(base) \
    {base + 0, 9344, 66688, 0}, {base + 9344, 38112, 66688, 0}, \
    {base + 47456, 30624, 66688, 0}, {base + 78080, 9328, 66688, 0}, \
    {base + 87408, 46272, 66688, 0}

#define AyamePortrait(base) \
    {base + 0, 9344, 66688, 0}, {base + 9344, 37136, 66688, 0}, \
    {base + 46480, 30544, 66688, 0}, {base + 77024, 9328, 66688, 0}, \
    {base + 86352, 29920, 66688, 0}

#define JapaneseTesshuPortrait(base) \
    {base + 0, 11216, 66688, 0}, {base + 11216, 43536, 66688, 0}, \
    {base + 54752, 33536, 66688, 0}, {base + 88288, 9856, 66688, 0}, \
    {base + 98144, 38736, 66688, 0}

#define TesshuPortrait(base) \
    {base + 0, 12608, 66688, 0}, {base + 12608, 42144, 66688, 0}, \
    {base + 54752, 34640, 66688, 0}, {base + 89392, 10672, 66688, 0}, \
    {base + 100064, 40848, 66688, 0}

#define SCENE(pages, stage, portrait) \
    {pages, stage(pages##Bytes), portrait(pages##Bytes + stage##Bytes)}

DATA_SECTION ArchiveEntry stageResults[6][3][11][19] = {
    { // Japanese
        { // Rikimaru
            SCENE(JapanesePages, Stage00, RikimaruPortrait),
            SCENE(JapanesePages, Stage01, RikimaruPortrait),
            SCENE(JapanesePages, Stage02, RikimaruPortrait),
            SCENE(JapanesePages, Stage03, RikimaruPortrait),
            SCENE(JapanesePages, Stage04, RikimaruPortrait),
            SCENE(JapanesePages, Stage05, RikimaruPortrait),
            SCENE(JapanesePages, Stage06, RikimaruPortrait),
            SCENE(JapanesePages, Stage07, RikimaruPortrait),
            SCENE(JapanesePages, Stage08, RikimaruPortrait),
            SCENE(JapanesePages, Stage09, RikimaruPortrait),
            SCENE(JapanesePages, Stage17, RikimaruPortrait),
        },
        { // Ayame
            SCENE(JapanesePages, Stage00, AyamePortrait),
            SCENE(JapanesePages, Stage01, AyamePortrait),
            SCENE(JapanesePages, Stage02, AyamePortrait),
            SCENE(JapanesePages, Stage03, AyamePortrait),
            SCENE(JapanesePages, Stage04, AyamePortrait),
            SCENE(JapanesePages, AlternateStage05, AyamePortrait),
            SCENE(JapanesePages, Stage06, AyamePortrait),
            SCENE(JapanesePages, AlternateStage07, AyamePortrait),
            SCENE(JapanesePages, Stage08, AyamePortrait),
            SCENE(JapanesePages, Stage09, AyamePortrait),
            NO_SCENE,
        },
        { // Tesshu
            SCENE(JapaneseTesshuPages, Stage00, JapaneseTesshuPortrait),
            NO_SCENE,
            SCENE(JapaneseTesshuPages, Stage02, JapaneseTesshuPortrait),
            SCENE(JapaneseTesshuPages, Stage03, JapaneseTesshuPortrait),
            SCENE(JapaneseTesshuPages, Stage04, JapaneseTesshuPortrait),
            SCENE(JapaneseTesshuPages, AlternateStage05, JapaneseTesshuPortrait),
            SCENE(JapaneseTesshuPages, Stage06, JapaneseTesshuPortrait),
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
        },
    },
    { // English
        { // Rikimaru
            SCENE(EnglishPages, Stage00, RikimaruPortrait),
            SCENE(EnglishPages, Stage01, RikimaruPortrait),
            SCENE(EnglishPages, Stage02, RikimaruPortrait),
            SCENE(EnglishPages, Stage03, RikimaruPortrait),
            SCENE(EnglishPages, Stage04, RikimaruPortrait),
            SCENE(EnglishPages, Stage05, RikimaruPortrait),
            SCENE(EnglishPages, Stage06, RikimaruPortrait),
            SCENE(EnglishPages, Stage07, RikimaruPortrait),
            SCENE(EnglishPages, Stage08, RikimaruPortrait),
            SCENE(EnglishPages, Stage09, RikimaruPortrait),
            SCENE(EnglishPages, Stage17, RikimaruPortrait),
        },
        { // Ayame
            SCENE(EnglishPages, Stage00, AyamePortrait),
            SCENE(EnglishPages, Stage01, AyamePortrait),
            SCENE(EnglishPages, Stage02, AyamePortrait),
            SCENE(EnglishPages, Stage03, AyamePortrait),
            SCENE(EnglishPages, Stage04, AyamePortrait),
            SCENE(EnglishPages, AlternateStage05, AyamePortrait),
            SCENE(EnglishPages, Stage06, AyamePortrait),
            SCENE(EnglishPages, AlternateStage07, AyamePortrait),
            SCENE(EnglishPages, Stage08, AyamePortrait),
            SCENE(EnglishPages, Stage09, AyamePortrait),
            NO_SCENE,
        },
        { // Tesshu
            SCENE(EnglishTesshuPages, Stage00, TesshuPortrait),
            NO_SCENE,
            SCENE(EnglishTesshuPages, Stage02, TesshuPortrait),
            SCENE(EnglishTesshuPages, Stage03, TesshuPortrait),
            SCENE(EnglishTesshuPages, Stage04, TesshuPortrait),
            SCENE(EnglishTesshuPages, AlternateStage05, TesshuPortrait),
            SCENE(EnglishTesshuPages, Stage06, TesshuPortrait),
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
        },
    },
    { // French
        { // Rikimaru
            SCENE(FrenchPages, Stage00, RikimaruPortrait),
            SCENE(FrenchPages, Stage01, RikimaruPortrait),
            SCENE(FrenchPages, Stage02, RikimaruPortrait),
            SCENE(FrenchPages, Stage03, RikimaruPortrait),
            SCENE(FrenchPages, Stage04, RikimaruPortrait),
            SCENE(FrenchPages, Stage05, RikimaruPortrait),
            SCENE(FrenchPages, Stage06, RikimaruPortrait),
            SCENE(FrenchPages, Stage07, RikimaruPortrait),
            SCENE(FrenchPages, Stage08, RikimaruPortrait),
            SCENE(FrenchPages, Stage09, RikimaruPortrait),
            SCENE(FrenchPages, Stage17, RikimaruPortrait),
        },
        { // Ayame
            SCENE(FrenchPages, Stage00, AyamePortrait),
            SCENE(FrenchPages, Stage01, AyamePortrait),
            SCENE(FrenchPages, Stage02, AyamePortrait),
            SCENE(FrenchPages, Stage03, AyamePortrait),
            SCENE(FrenchPages, Stage04, AyamePortrait),
            SCENE(FrenchPages, AlternateStage05, AyamePortrait),
            SCENE(FrenchPages, Stage06, AyamePortrait),
            SCENE(FrenchPages, AlternateStage07, AyamePortrait),
            SCENE(FrenchPages, Stage08, AyamePortrait),
            SCENE(FrenchPages, Stage09, AyamePortrait),
            NO_SCENE,
        },
        { // Tesshu
            SCENE(FrenchTesshuPages, Stage00, TesshuPortrait),
            NO_SCENE,
            SCENE(FrenchTesshuPages, Stage02, TesshuPortrait),
            SCENE(FrenchTesshuPages, Stage03, TesshuPortrait),
            SCENE(FrenchTesshuPages, Stage04, TesshuPortrait),
            SCENE(FrenchTesshuPages, AlternateStage05, TesshuPortrait),
            SCENE(FrenchTesshuPages, Stage06, TesshuPortrait),
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
        },
    },
    { // German
        { // Rikimaru
            SCENE(GermanPages, Stage00, RikimaruPortrait),
            SCENE(GermanPages, Stage01, RikimaruPortrait),
            SCENE(GermanPages, Stage02, RikimaruPortrait),
            SCENE(GermanPages, Stage03, RikimaruPortrait),
            SCENE(GermanPages, Stage04, RikimaruPortrait),
            SCENE(GermanPages, Stage05, RikimaruPortrait),
            SCENE(GermanPages, Stage06, RikimaruPortrait),
            SCENE(GermanPages, Stage07, RikimaruPortrait),
            SCENE(GermanPages, Stage08, RikimaruPortrait),
            SCENE(GermanPages, Stage09, RikimaruPortrait),
            SCENE(GermanPages, Stage17, RikimaruPortrait),
        },
        { // Ayame
            SCENE(GermanPages, Stage00, AyamePortrait),
            SCENE(GermanPages, Stage01, AyamePortrait),
            SCENE(GermanPages, Stage02, AyamePortrait),
            SCENE(GermanPages, Stage03, AyamePortrait),
            SCENE(GermanPages, Stage04, AyamePortrait),
            SCENE(GermanPages, AlternateStage05, AyamePortrait),
            SCENE(GermanPages, Stage06, AyamePortrait),
            SCENE(GermanPages, AlternateStage07, AyamePortrait),
            SCENE(GermanPages, Stage08, AyamePortrait),
            SCENE(GermanPages, Stage09, AyamePortrait),
            NO_SCENE,
        },
        { // Tesshu
            SCENE(GermanTesshuPages, Stage00, TesshuPortrait),
            NO_SCENE,
            SCENE(GermanTesshuPages, Stage02, TesshuPortrait),
            SCENE(GermanTesshuPages, Stage03, TesshuPortrait),
            SCENE(GermanTesshuPages, Stage04, TesshuPortrait),
            SCENE(GermanTesshuPages, AlternateStage05, TesshuPortrait),
            SCENE(GermanTesshuPages, Stage06, TesshuPortrait),
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
        },
    },
    { // Spanish
        { // Rikimaru
            SCENE(SpanishPages, Stage00, RikimaruPortrait),
            SCENE(SpanishPages, Stage01, RikimaruPortrait),
            SCENE(SpanishPages, Stage02, RikimaruPortrait),
            SCENE(SpanishPages, Stage03, RikimaruPortrait),
            SCENE(SpanishPages, Stage04, RikimaruPortrait),
            SCENE(SpanishPages, Stage05, RikimaruPortrait),
            SCENE(SpanishPages, Stage06, RikimaruPortrait),
            SCENE(SpanishPages, Stage07, RikimaruPortrait),
            SCENE(SpanishPages, Stage08, RikimaruPortrait),
            SCENE(SpanishPages, Stage09, RikimaruPortrait),
            SCENE(SpanishPages, Stage17, RikimaruPortrait),
        },
        { // Ayame
            SCENE(SpanishPages, Stage00, AyamePortrait),
            SCENE(SpanishPages, Stage01, AyamePortrait),
            SCENE(SpanishPages, Stage02, AyamePortrait),
            SCENE(SpanishPages, Stage03, AyamePortrait),
            SCENE(SpanishPages, Stage04, AyamePortrait),
            SCENE(SpanishPages, AlternateStage05, AyamePortrait),
            SCENE(SpanishPages, Stage06, AyamePortrait),
            SCENE(SpanishPages, AlternateStage07, AyamePortrait),
            SCENE(SpanishPages, Stage08, AyamePortrait),
            SCENE(SpanishPages, Stage09, AyamePortrait),
            NO_SCENE,
        },
        { // Tesshu
            SCENE(SpanishTesshuPages, Stage00, TesshuPortrait),
            NO_SCENE,
            SCENE(SpanishTesshuPages, Stage02, TesshuPortrait),
            SCENE(SpanishTesshuPages, Stage03, TesshuPortrait),
            SCENE(SpanishTesshuPages, Stage04, TesshuPortrait),
            SCENE(SpanishTesshuPages, AlternateStage05, TesshuPortrait),
            SCENE(SpanishTesshuPages, Stage06, TesshuPortrait),
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
        },
    },
    { // Italian
        { // Rikimaru
            SCENE(ItalianPages, Stage00, RikimaruPortrait),
            SCENE(ItalianPages, Stage01, RikimaruPortrait),
            SCENE(ItalianPages, Stage02, RikimaruPortrait),
            SCENE(ItalianPages, Stage03, RikimaruPortrait),
            SCENE(ItalianPages, Stage04, RikimaruPortrait),
            SCENE(ItalianPages, Stage05, RikimaruPortrait),
            SCENE(ItalianPages, Stage06, RikimaruPortrait),
            SCENE(ItalianPages, Stage07, RikimaruPortrait),
            SCENE(ItalianPages, Stage08, RikimaruPortrait),
            SCENE(ItalianPages, Stage09, RikimaruPortrait),
            SCENE(ItalianPages, Stage17, RikimaruPortrait),
        },
        { // Ayame
            SCENE(ItalianPages, Stage00, AyamePortrait),
            SCENE(ItalianPages, Stage01, AyamePortrait),
            SCENE(ItalianPages, Stage02, AyamePortrait),
            SCENE(ItalianPages, Stage03, AyamePortrait),
            SCENE(ItalianPages, Stage04, AyamePortrait),
            SCENE(ItalianPages, AlternateStage05, AyamePortrait),
            SCENE(ItalianPages, Stage06, AyamePortrait),
            SCENE(ItalianPages, AlternateStage07, AyamePortrait),
            SCENE(ItalianPages, Stage08, AyamePortrait),
            SCENE(ItalianPages, Stage09, AyamePortrait),
            NO_SCENE,
        },
        { // Tesshu
            SCENE(ItalianTesshuPages, Stage00, TesshuPortrait),
            NO_SCENE,
            SCENE(ItalianTesshuPages, Stage02, TesshuPortrait),
            SCENE(ItalianTesshuPages, Stage03, TesshuPortrait),
            SCENE(ItalianTesshuPages, Stage04, TesshuPortrait),
            SCENE(ItalianTesshuPages, AlternateStage05, TesshuPortrait),
            SCENE(ItalianTesshuPages, Stage06, TesshuPortrait),
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
            NO_SCENE,
        },
    },
};

// The release 6 variant uses two alternate pages at the end of the English group.
DATA_SECTION ArchiveEntry masterResults[7][3][14] = {
    { // Japanese
        { // Rikimaru
            JapanesePages,
            {255600, 79296, 263296, 0}, {334896, 80240, 263296, 0},
            {415136, 84304, 263296, 0}, {499440, 84896, 263296, 0},
            {584336, 127632, 287872, 0}, {711968, 39472, 66688, 0},
        },
        { // Ayame
            JapanesePages,
            {255600, 79296, 263296, 0}, {334896, 80240, 263296, 0},
            {415136, 84304, 263296, 0}, {499440, 84896, 263296, 0},
            {584336, 127632, 287872, 0}, {711968, 39472, 66688, 0},
        },
        { // Tesshu
            JapaneseTesshuPages,
            {260992, 79296, 263296, 0}, {340288, 80240, 263296, 0},
            {420528, 84304, 263296, 0}, {504832, 84896, 263296, 0},
            {589728, 86064, 287872, 0}, {675792, 39472, 66688, 0},
        },
    },
    { // English
        { // Rikimaru
            EnglishPages,
            {266448, 74928, 263296, 0}, {341376, 75520, 263296, 0},
            {416896, 120576, 263296, 0}, {537472, 84896, 263296, 0},
            {622368, 127632, 287872, 0}, {750000, 39472, 66688, 0},
        },
        { // Ayame
            EnglishPages,
            {266448, 74928, 263296, 0}, {341376, 75520, 263296, 0},
            {416896, 120576, 263296, 0}, {537472, 84896, 263296, 0},
            {622368, 127632, 287872, 0}, {750000, 39472, 66688, 0},
        },
        { // Tesshu
            EnglishTesshuPages,
            {276688, 74928, 263296, 0}, {351616, 75520, 263296, 0},
            {427136, 120576, 263296, 0}, {547712, 84896, 263296, 0},
            {632608, 86064, 287872, 0}, {718672, 39472, 66688, 0},
        },
    },
    { // French
        { // Rikimaru
            FrenchPages,
            {277392, 80880, 263296, 0}, {358272, 80976, 263296, 0},
            {439248, 127872, 263296, 0}, {567120, 84896, 263296, 0},
            {652016, 127632, 287872, 0}, {779648, 39472, 66688, 0},
        },
        { // Ayame
            FrenchPages,
            {277392, 80880, 263296, 0}, {358272, 80976, 263296, 0},
            {439248, 127872, 263296, 0}, {567120, 84896, 263296, 0},
            {652016, 127632, 287872, 0}, {779648, 39472, 66688, 0},
        },
        { // Tesshu
            FrenchTesshuPages,
            {282800, 80880, 263296, 0}, {363680, 80976, 263296, 0},
            {444656, 127872, 263296, 0}, {572528, 84896, 263296, 0},
            {657424, 86064, 287872, 0}, {743488, 39472, 66688, 0},
        },
    },
    { // German
        { // Rikimaru
            GermanPages,
            {277200, 84800, 263296, 0}, {362000, 86992, 263296, 0},
            {448992, 121472, 263296, 0}, {570464, 84896, 263296, 0},
            {655360, 127632, 287872, 0}, {782992, 39472, 66688, 0},
        },
        { // Ayame
            GermanPages,
            {277200, 84800, 263296, 0}, {362000, 86992, 263296, 0},
            {448992, 121472, 263296, 0}, {570464, 84896, 263296, 0},
            {655360, 127632, 287872, 0}, {782992, 39472, 66688, 0},
        },
        { // Tesshu
            GermanTesshuPages,
            {291104, 84800, 263296, 0}, {375904, 86992, 263296, 0},
            {462896, 121472, 263296, 0}, {584368, 84896, 263296, 0},
            {669264, 86064, 287872, 0}, {755328, 39472, 66688, 0},
        },
    },
    { // Spanish
        { // Rikimaru
            SpanishPages,
            {279872, 79792, 263296, 0}, {359664, 85136, 263296, 0},
            {444800, 133664, 263296, 0}, {578464, 84896, 263296, 0},
            {663360, 127632, 287872, 0}, {790992, 39472, 66688, 0},
        },
        { // Ayame
            SpanishPages,
            {279872, 79792, 263296, 0}, {359664, 85328, 263296, 0},
            {444992, 133664, 263296, 0}, {578656, 84896, 263296, 0},
            {663552, 127632, 287872, 0}, {791184, 39472, 66688, 0},
        },
        { // Tesshu
            SpanishTesshuPages,
            {288976, 79792, 263296, 0}, {368768, 85136, 263296, 0},
            {453904, 133664, 263296, 0}, {587568, 84896, 263296, 0},
            {672464, 86064, 287872, 0}, {758528, 39472, 66688, 0},
        },
    },
    { // Italian
        { // Rikimaru
            ItalianPages,
            {274560, 81952, 263296, 0}, {356512, 86624, 263296, 0},
            {443136, 132336, 263296, 0}, {575472, 84896, 263296, 0},
            {660368, 127632, 287872, 0}, {788000, 39472, 66688, 0},
        },
        { // Ayame
            ItalianPages,
            {274560, 81952, 263296, 0}, {356512, 86624, 263296, 0},
            {443136, 132336, 263296, 0}, {575472, 84896, 263296, 0},
            {660368, 127632, 287872, 0}, {788000, 39472, 66688, 0},
        },
        { // Tesshu
            ItalianTesshuPages,
            {291424, 81952, 263296, 0}, {373376, 86624, 263296, 0},
            {460000, 132336, 263296, 0}, {592336, 84896, 263296, 0},
            {677232, 86064, 287872, 0}, {763296, 39472, 66688, 0},
        },
    },
    { // Release 6
        { // Rikimaru
            EnglishPages,
            {266448, 74928, 263296, 0}, {789472, 75872, 263296, 0},
            {865344, 121312, 263296, 0}, {537472, 84896, 263296, 0},
            {622368, 127632, 287872, 0}, {750000, 39472, 66688, 0},
        },
        { // Ayame
            EnglishPages,
            {266448, 74928, 263296, 0}, {789472, 75872, 263296, 0},
            {865344, 121312, 263296, 0}, {537472, 84896, 263296, 0},
            {622368, 127632, 287872, 0}, {750000, 39472, 66688, 0},
        },
        { // Tesshu
            EnglishTesshuPages,
            {276688, 74928, 263296, 0}, {758144, 75872, 263296, 0},
            {834016, 121312, 263296, 0}, {547712, 84896, 263296, 0},
            {632608, 86064, 287872, 0}, {718672, 39472, 66688, 0},
        },
    },
};

// Rikimaru and Ayame have five model and animation entries after the seventh page.
DATA_SECTION ArchiveEntry monzenResults[6][3][12] = {
    { // Japanese
        { // Rikimaru
            JapanesePages,
            {255600, 70272, 66688, 0}, {325872, 4272, 7696, 0},
            {330144, 3648, 19248, 0}, {333792, 563504, 1079424, 0},
            {897296, 18608, 60912, 0}, {915904, 119840, 124576, 0},
        },
        { // Ayame
            JapanesePages,
            {255600, 70272, 66688, 0}, {325872, 4272, 7696, 0},
            {330144, 3648, 19248, 0}, {333792, 563504, 1079424, 0},
            {897296, 18608, 60912, 0}, {915904, 119840, 124576, 0},
        },
        { // Tesshu
            JapaneseTesshuPages,
            {260992, 186304, 287872, 0}, {447296, 181264, 287872, 0},
            {628560, 137168, 287872, 0}, NO_ENTRY,
            NO_ENTRY, NO_ENTRY,
        },
    },
    { // English
        { // Rikimaru
            EnglishPages,
            {266448, 70272, 66688, 0}, {336720, 4272, 7696, 0},
            {340992, 3648, 19248, 0}, {344640, 563504, 1079424, 0},
            {908144, 18608, 60912, 0}, {926752, 119840, 124576, 0},
        },
        { // Ayame
            EnglishPages,
            {266448, 70272, 66688, 0}, {336720, 4272, 7696, 0},
            {340992, 3648, 19248, 0}, {344640, 563504, 1079424, 0},
            {908144, 18608, 60912, 0}, {926752, 119840, 124576, 0},
        },
        { // Tesshu
            EnglishTesshuPages,
            {276688, 186304, 287872, 0}, {462992, 181264, 287872, 0},
            {644256, 137168, 287872, 0}, NO_ENTRY,
            NO_ENTRY, NO_ENTRY,
        },
    },
    { // French
        { // Rikimaru
            FrenchPages,
            {277392, 70272, 66688, 0}, {347664, 4272, 7696, 0},
            {351936, 3648, 19248, 0}, {355584, 563504, 1079424, 0},
            {919088, 18608, 60912, 0}, {937696, 119840, 124576, 0},
        },
        { // Ayame
            FrenchPages,
            {277392, 70272, 66688, 0}, {347664, 4272, 7696, 0},
            {351936, 3648, 19248, 0}, {355584, 563504, 1079424, 0},
            {919088, 18608, 60912, 0}, {937696, 119840, 124576, 0},
        },
        { // Tesshu
            FrenchTesshuPages,
            {282800, 186304, 287872, 0}, {469104, 181264, 287872, 0},
            {650368, 137168, 287872, 0}, NO_ENTRY,
            NO_ENTRY, NO_ENTRY,
        },
    },
    { // German
        { // Rikimaru
            GermanPages,
            {277200, 70272, 66688, 0}, {347472, 4272, 7696, 0},
            {351744, 3648, 19248, 0}, {355392, 563504, 1079424, 0},
            {918896, 18608, 60912, 0}, {937504, 119840, 124576, 0},
        },
        { // Ayame
            GermanPages,
            {277200, 70272, 66688, 0}, {347472, 4272, 7696, 0},
            {351744, 3648, 19248, 0}, {355392, 563504, 1079424, 0},
            {918896, 18608, 60912, 0}, {937504, 119840, 124576, 0},
        },
        { // Tesshu
            GermanTesshuPages,
            {291104, 186304, 287872, 0}, {477408, 181264, 287872, 0},
            {658672, 137168, 287872, 0}, NO_ENTRY,
            NO_ENTRY, NO_ENTRY,
        },
    },
    { // Spanish
        { // Rikimaru
            SpanishPages,
            {279872, 70272, 66688, 0}, {350144, 4272, 7696, 0},
            {354416, 3648, 19248, 0}, {358064, 563504, 1079424, 0},
            {921568, 18608, 60912, 0}, {940176, 119840, 124576, 0},
        },
        { // Ayame
            SpanishPages,
            {279872, 70272, 66688, 0}, {350144, 4272, 7696, 0},
            {354416, 3648, 19248, 0}, {358064, 563504, 1079424, 0},
            {921568, 18608, 60912, 0}, {940176, 119840, 124576, 0},
        },
        { // Tesshu
            SpanishTesshuPages,
            {288976, 186304, 287872, 0}, {475280, 181264, 287872, 0},
            {656544, 137168, 287872, 0}, NO_ENTRY,
            NO_ENTRY, NO_ENTRY,
        },
    },
    { // Italian
        { // Rikimaru
            ItalianPages,
            {274560, 70272, 66688, 0}, {344832, 4272, 7696, 0},
            {349104, 3648, 19248, 0}, {352752, 563504, 1079424, 0},
            {916256, 18608, 60912, 0}, {934864, 119840, 124576, 0},
        },
        { // Ayame
            ItalianPages,
            {274560, 70272, 66688, 0}, {344832, 4272, 7696, 0},
            {349104, 3648, 19248, 0}, {352752, 563504, 1079424, 0},
            {916256, 18608, 60912, 0}, {934864, 119840, 124576, 0},
        },
        { // Tesshu
            ItalianTesshuPages,
            {291424, 186304, 287872, 0}, {477728, 181264, 287872, 0},
            {658992, 137168, 287872, 0}, NO_ENTRY,
            NO_ENTRY, NO_ENTRY,
        },
    },
};
