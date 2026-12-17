#include "area_loading.h"
#include "linkage.h"

// These tables follow the three stage-event directories. The six scene
// slots share groups of up to four area IDs and the stage's mesh data.
// No direct caller of the directories survives in the retail build.
struct SceneAreas {
    int count, areas[4];
};

struct SceneGeometry {
    SceneAreas *scenes[6];
    AreaGeometry *geometry;
};

struct SceneBindings {
    BindingShift *shifts;
    int variant, reserved;
};

extern AreaGeometry stage0Geometry[];
extern AreaGeometry stage16Geometry[];
extern AreaGeometry stage1Geometry[];
extern AreaGeometry stage2Geometry[];
extern AreaGeometry stage3Geometry[];
extern AreaGeometry stage4Geometry[];
extern AreaGeometry stage5Geometry[];
extern AreaGeometry stage6Geometry[];
extern AreaGeometry stage7Geometry[];
extern AreaGeometry stage8Geometry[];
extern AreaGeometry stage9Geometry[];
extern AreaGeometry stage17Geometry[];

DATA_SECTION SceneAreas rikimaruStage0Scene0Areas = {1, {0}};
DATA_SECTION SceneAreas rikimaruStage0Scene1Areas = {1, {2}};
DATA_SECTION SceneAreas rikimaruStage1Scene0Areas = {};
DATA_SECTION SceneAreas rikimaruStage1Scene1Areas = {1, {14}};
DATA_SECTION SceneAreas rikimaruStage1Scene2Areas = {1, {14}};
DATA_SECTION SceneAreas rikimaruStage2Scene0Areas = {4, {1, 0, 2, 3}};
DATA_SECTION SceneAreas rikimaruStage2Scene2Areas = {3, {14, 15, 16}};
DATA_SECTION SceneAreas rikimaruStage3Scene0Areas = {2, {0, 1}};
DATA_SECTION SceneAreas rikimaruStage3Scene1Areas = {1, {8}};
DATA_SECTION SceneAreas rikimaruStage3Scene2Areas = {3, {12, 0, 11}};
DATA_SECTION SceneAreas rikimaruStage3Scene3Areas = {3, {12, 0, 11}};
DATA_SECTION SceneAreas rikimaruStage4Scene0Areas = {3, {7, 8, 9}};
DATA_SECTION SceneAreas rikimaruStage4Scene1Areas = {3, {7, 8, 9}};
DATA_SECTION SceneAreas rikimaruStage4Scene2Areas = {3, {7, 8, 9}};
DATA_SECTION SceneAreas rikimaruStage5Scene0Areas = {2, {0, 1}};
DATA_SECTION SceneAreas rikimaruStage5Scene1Areas = {2, {1, 2}};
DATA_SECTION SceneAreas rikimaruStage5Scene2Areas = {1, {3}};
DATA_SECTION SceneAreas rikimaruStage5Scene3Areas = {2, {4, 5}};
DATA_SECTION SceneAreas rikimaruStage5Scene4Areas = {2, {7, 8}};
DATA_SECTION SceneAreas rikimaruStage5Scene5Areas = {1, {0}};
DATA_SECTION SceneAreas rikimaruStage6Scene0Areas = {1, {9}};
DATA_SECTION SceneAreas rikimaruStage7Scene0Areas = {1, {11}};
DATA_SECTION SceneAreas rikimaruStage7Scene1Areas = {1, {11}};
DATA_SECTION SceneAreas rikimaruStage8Scene0Areas = {1, {7}};
DATA_SECTION SceneAreas rikimaruStage9Scene0Areas = {1, {4}};
DATA_SECTION SceneAreas rikimaruStage16Scene0Areas = {1, {0}};
DATA_SECTION SceneAreas rikimaruStage17Scene0Areas = {1, {2}};

DATA_SECTION SceneGeometry rikimaruSceneGeometry[31] = {
    { // Stage 0
        {
            &rikimaruStage0Scene0Areas, &rikimaruStage0Scene1Areas,
        },
        stage0Geometry
    },
    { // Stage 1
        {
            &rikimaruStage1Scene0Areas, &rikimaruStage1Scene1Areas,
            &rikimaruStage1Scene2Areas,
        },
        stage1Geometry
    },
    { // Stage 2
        {
            &rikimaruStage2Scene0Areas, &rikimaruStage2Scene0Areas,
            &rikimaruStage2Scene2Areas,
        },
        stage2Geometry
    },
    { // Stage 3
        {
            &rikimaruStage3Scene0Areas, &rikimaruStage3Scene1Areas,
            &rikimaruStage3Scene2Areas, &rikimaruStage3Scene3Areas,
        },
        stage3Geometry
    },
    { // Stage 4
        {
            &rikimaruStage4Scene0Areas, &rikimaruStage4Scene1Areas,
            &rikimaruStage4Scene2Areas,
        },
        stage4Geometry
    },
    { // Stage 5
        {
            &rikimaruStage5Scene0Areas, &rikimaruStage5Scene1Areas,
            &rikimaruStage5Scene2Areas, &rikimaruStage5Scene3Areas,
            &rikimaruStage5Scene4Areas, &rikimaruStage5Scene5Areas,
        },
        stage5Geometry
    },
    { // Stage 6
        {
            &rikimaruStage6Scene0Areas, &rikimaruStage6Scene0Areas,
            &rikimaruStage6Scene0Areas,
        },
        stage6Geometry
    },
    { // Stage 7
        {
            &rikimaruStage7Scene0Areas, &rikimaruStage7Scene1Areas,
        },
        stage7Geometry
    },
    { // Stage 8
        {
            &rikimaruStage8Scene0Areas, &rikimaruStage8Scene0Areas,
        },
        stage8Geometry
    },
    { // Stage 9
        {
            &rikimaruStage9Scene0Areas, &rikimaruStage9Scene0Areas,
            &rikimaruStage9Scene0Areas, &rikimaruStage9Scene0Areas,
            &rikimaruStage9Scene0Areas, &rikimaruStage9Scene0Areas,
        },
        stage9Geometry
    },
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    { // Stage 16
        {
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas,
        },
        stage16Geometry
    },
    { // Stage 17
        {
            &rikimaruStage17Scene0Areas, &rikimaruStage17Scene0Areas,
        },
        stage17Geometry
    },
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    { // Stage 28
        {
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas,
        },
        stage16Geometry
    },
    {{0}, 0},
    {{0}, 0},
};

DATA_SECTION SceneBindings rikimaruSceneBindings[31] = {
    {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    {stage3BindingShifts, 1, 0},
};

DATA_SECTION SceneAreas ayameStage0Scene0Areas = {1, {2}};
DATA_SECTION SceneAreas ayameStage0Scene1Areas = {1, {2}};
DATA_SECTION SceneAreas ayameStage0Scene2Areas = {1, {2}};
DATA_SECTION SceneAreas ayameStage0Scene3Areas = {1, {2}};
DATA_SECTION SceneAreas ayameStage3Scene0Areas = {3, {12, 0, 11}};
DATA_SECTION SceneAreas ayameStage3Scene1Areas = {3, {12, 0, 11}};
DATA_SECTION SceneAreas ayameStage3Scene2Areas = {1, {8}};
DATA_SECTION SceneAreas ayameStage6Scene0Areas = {1, {0}};
DATA_SECTION SceneAreas ayameStage6Scene1Areas = {1, {9}};
DATA_SECTION SceneAreas ayameStage7Scene0Areas = {2, {11, 9}};
DATA_SECTION SceneAreas ayameStage7Scene1Areas = {2, {11, 9}};
DATA_SECTION SceneAreas ayameStage7Scene2Areas = {1, {0, 2}};
DATA_SECTION SceneAreas ayameStage8Scene0Areas = {1, {7}};
DATA_SECTION SceneAreas ayameStage9Scene0Areas = {1, {4}};
DATA_SECTION SceneAreas ayameStage9Scene3Areas = {1, {5}};

DATA_SECTION SceneGeometry ayameSceneGeometry[31] = {
    { // Stage 0
        {
            &ayameStage0Scene0Areas, &ayameStage0Scene1Areas,
            &ayameStage0Scene2Areas, &ayameStage0Scene3Areas,
        },
        stage0Geometry
    },
    { // Stage 1
        {
            &rikimaruStage1Scene1Areas, &rikimaruStage1Scene1Areas,
        },
        stage1Geometry
    },
    { // Stage 2
        {
            &rikimaruStage2Scene2Areas, &rikimaruStage2Scene2Areas,
        },
        stage2Geometry
    },
    { // Stage 3
        {
            &ayameStage3Scene0Areas, &ayameStage3Scene1Areas,
            &ayameStage3Scene2Areas,
        },
        stage3Geometry
    },
    { // Stage 4
        {
            &rikimaruStage4Scene0Areas, &rikimaruStage4Scene0Areas,
            &rikimaruStage4Scene1Areas, &rikimaruStage4Scene2Areas,
        },
        stage4Geometry
    },
    { // Stage 5
        {
            &rikimaruStage5Scene0Areas, &rikimaruStage5Scene1Areas,
            &rikimaruStage5Scene2Areas, &rikimaruStage5Scene3Areas,
            &rikimaruStage5Scene4Areas, &rikimaruStage5Scene5Areas,
        },
        stage5Geometry
    },
    { // Stage 6
        {
            &ayameStage6Scene0Areas, &ayameStage6Scene1Areas,
        },
        stage6Geometry
    },
    { // Stage 7
        {
            &ayameStage7Scene0Areas, &ayameStage7Scene1Areas,
            &ayameStage7Scene2Areas, &ayameStage7Scene2Areas,
        },
        stage7Geometry
    },
    { // Stage 8
        {
            &ayameStage8Scene0Areas, &ayameStage8Scene0Areas,
            &ayameStage8Scene0Areas, &ayameStage8Scene0Areas,
        },
        stage8Geometry
    },
    { // Stage 9
        {
            &ayameStage9Scene0Areas, &ayameStage9Scene0Areas,
            &ayameStage9Scene0Areas, &ayameStage9Scene3Areas,
            &ayameStage9Scene3Areas, &ayameStage9Scene3Areas,
        },
        stage9Geometry
    },
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    { // Stage 16
        {
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas,
        },
        stage16Geometry
    },
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    { // Stage 28
        {
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas,
        },
        stage16Geometry
    },
    {{0}, 0},
    {{0}, 0},
};

DATA_SECTION SceneBindings ayameSceneBindings[31] = {
    {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    {stage3BindingShifts, 0, 0},
};

// Two additional groups immediately precede Tesshu's stage 0 lists.
DATA_SECTION SceneAreas spareSceneAreasA = {1, {12}};
DATA_SECTION SceneAreas spareSceneAreasB = {1, {12}};

DATA_SECTION SceneAreas tesshuStage0Scene0Areas = {1, {2}};
DATA_SECTION SceneAreas tesshuStage0Scene1Areas = {1, {0}};
DATA_SECTION SceneAreas tesshuStage0Scene2Areas = {1, {0}};
DATA_SECTION SceneAreas tesshuStage0Scene3Areas = {1, {0}};
DATA_SECTION SceneAreas tesshuStage0Scene4Areas = {};
DATA_SECTION SceneAreas tesshuStage3Scene0Areas = {1, {6}};
DATA_SECTION SceneAreas tesshuStage3Scene1Areas = {2, {12, 11}};
DATA_SECTION SceneAreas tesshuStage4Scene0Areas = {2, {10, 11, 12}};
DATA_SECTION SceneAreas tesshuStage6Scene0Areas = {1, {10}};
DATA_SECTION SceneAreas tesshuStage6Scene1Areas = {1, {3}};

DATA_SECTION SceneGeometry tesshuSceneGeometry[31] = {
    { // Stage 0
        {
            &tesshuStage0Scene0Areas, &tesshuStage0Scene1Areas,
            &tesshuStage0Scene2Areas, &tesshuStage0Scene3Areas,
            &tesshuStage0Scene4Areas,
        },
        stage0Geometry
    },
    { // Stage 1
        {
            &rikimaruStage1Scene0Areas, &rikimaruStage1Scene1Areas,
        },
        stage1Geometry
    },
    { // Stage 2
        {
            &rikimaruStage2Scene2Areas, &rikimaruStage2Scene2Areas,
        },
        stage2Geometry
    },
    { // Stage 3
        {
            &tesshuStage3Scene0Areas, &tesshuStage3Scene1Areas,
        },
        stage3Geometry
    },
    { // Stage 4
        {
            &tesshuStage4Scene0Areas, &tesshuStage4Scene0Areas,
        },
        stage4Geometry
    },
    { // Stage 5
        {
            &rikimaruStage5Scene1Areas, &rikimaruStage5Scene1Areas,
            &rikimaruStage5Scene2Areas, &rikimaruStage5Scene3Areas,
            &rikimaruStage5Scene4Areas, &rikimaruStage5Scene5Areas,
        },
        stage5Geometry
    },
    { // Stage 6
        {
            &tesshuStage6Scene0Areas, &tesshuStage6Scene1Areas,
        },
        stage6Geometry
    },
    { // Stage 7
        {
            &rikimaruStage7Scene0Areas, &rikimaruStage7Scene1Areas,
        },
        stage7Geometry
    },
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    { // Stage 16
        {
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas,
        },
        stage16Geometry
    },
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    {{0}, 0},
    { // Stage 28
        {
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas, &rikimaruStage16Scene0Areas,
            &rikimaruStage16Scene0Areas,
        },
        stage16Geometry
    },
    {{0}, 0},
    {{0}, 0},
};

DATA_SECTION SceneBindings tesshuSceneBindings[31] = {
    {0, 0, 0}, {0, 0, 0}, {0, 0, 0},
    {stage3BindingShifts, 0, 0},
};
