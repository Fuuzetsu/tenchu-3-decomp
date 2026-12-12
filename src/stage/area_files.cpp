#include "area_loading.h"
#include "linkage.h"

// Empty positions keep mesh IDs aligned with the stage tables.
DATA_SECTION const char *stage0MeshNames[] = {
    "stg_model\\ST00\\st00_a00.bgm",
    "stg_model\\ST00\\st00_a01.bgm",
    "stg_model\\ST00\\st00_a03_a04.bgm",
    "",
    "stg_model\\ST00\\st00_a02.bgm",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "stg_model\\ST03\\ST03_a14.bgm",
};

DATA_SECTION const char *stage1MeshNames[] = {
    "stg_model\\ST01\\st01_a03.bgm",
    "stg_model\\ST01\\st01_a04.bgm",
    "stg_model\\ST01\\st01_a02.bgm",
    "",
    "",
    "stg_model\\ST01\\st01_a05_a07.bgm",
    "",
    "stg_model\\ST01\\st01_a13.bgm",
    "stg_model\\ST01\\st01_a00.bgm",
    "stg_model\\ST01\\st01_a01.bgm",
    "stg_model\\ST01\\st01_a09.bgm",
    "stg_model\\ST01\\st01_a10.bgm",
    "stg_model\\ST01\\st01_a11.bgm",
    "stg_model\\ST01\\st01_a12.bgm",
    "stg_model\\ST01\\st01_a14.bgm",
};

DATA_SECTION const char *stage2MeshNames[] = {
    "stg_model\\ST02\\st02_a00.bgm",
    "stg_model\\ST02\\st02_a01.bgm",
    "stg_model\\ST02\\st02_a02.bgm",
    "stg_model\\ST02\\st02_a03.bgm",
    "stg_model\\ST02\\st02_a04.bgm",
    "stg_model\\ST02\\st02_a05.bgm",
    "stg_model\\ST02\\st02_a06.bgm",
    "stg_model\\ST02\\st02_a07.bgm",
    "stg_model\\ST02\\st02_a08.bgm",
    "stg_model\\ST02\\st02_a09.bgm",
    "stg_model\\ST02\\st02_a10.bgm",
    "stg_model\\ST02\\st02_a11_1.bgm",
    "stg_model\\ST02\\st02_a12.bgm",
    "stg_model\\ST02\\st02_a13.bgm",
};

DATA_SECTION const char *stage3MeshNames[] = {
    "stg_model\\ST03\\st03_a00.bgm",
    "stg_model\\ST03\\st03_a01_a02_a03.bgm",
    "",
    "",
    "stg_model\\ST03\\st03_a04.bgm",
    "stg_model\\ST03\\st03_a05.bgm",
    "stg_model\\ST03\\st03_a06.bgm",
    "stg_model\\ST03\\st03_a07.bgm",
    "stg_model\\ST03\\st03_a08.bgm",
    "stg_model\\ST03\\st03_a09.bgm",
    "stg_model\\ST03\\st03_a10.bgm",
    "stg_model\\ST03\\st03_a11.bgm",
    "stg_model\\ST03\\st03_a12.bgm",
    "stg_model\\ST03\\st03_a13.bgm",
    "stg_model\\ST03\\st03_a14.bgm",
};

DATA_SECTION const char *stage4MeshNames[] = {
    "stg_model\\ST04\\st04_a00.bgm",
    "stg_model\\ST04\\st04_a01.bgm",
    "stg_model\\ST04\\st04_a02.bgm",
    "stg_model\\ST04\\st04_a03.bgm",
    "",
    "stg_model\\ST04\\st04_a04_a05.bgm",
    "stg_model\\ST04\\st04_a06.bgm",
    "stg_model\\ST04\\st04_a07.bgm",
    "stg_model\\ST04\\st04_a08.bgm",
    "stg_model\\ST04\\st04_a09.bgm",
};

DATA_SECTION const char *stage5MeshNames[] = {
    "stg_model\\ST05\\st05_a00.bgm",
    "stg_model\\ST05\\st05_a01.bgm",
    "stg_model\\ST05\\st05_a02.bgm",
    "stg_model\\ST05\\st05_a03.bgm",
    "stg_model\\ST05\\st05_a04.bgm",
    "stg_model\\ST05\\st05_a05.bgm",
    "stg_model\\ST05\\st05_a06.bgm",
    "stg_model\\ST05\\st05_a07.bgm",
    "stg_model\\ST05\\st05_a08.bgm",
    "stg_model\\ST05\\st05_a09.bgm",
    "stg_model\\ST05\\st05_a10.bgm",
};

DATA_SECTION const char *stage6MeshNames[] = {
    "stg_model\\ST06\\st06_a00.bgm",
    "stg_model\\ST06\\st06_a01.bgm",
    "stg_model\\ST06\\st06_a02_a13.bgm",
    "",
    "stg_model\\ST06\\st06_a04_a05.bgm",
    "stg_model\\ST06\\st06_a03.bgm",
    "stg_model\\ST06\\st06_a06.bgm",
    "stg_model\\ST06\\st06_a07_a11.bgm",
    "stg_model\\ST06\\st06_a08_a12.bgm",
    "",
    "stg_model\\ST06\\st06_a09_a10.bgm",
};

DATA_SECTION const char *stage7MeshNames[] = {
    "stg_model\\ST07\\st07_a00.bgm",
    "stg_model\\ST07\\st07_a01.bgm",
    "stg_model\\ST07\\st07_a02.bgm",
    "stg_model\\ST07\\st07_a03.bgm",
    "stg_model\\ST07\\st07_a04.bgm",
    "stg_model\\ST07\\st07_a05.bgm",
    "stg_model\\ST07\\st07_a06.bgm",
    "stg_model\\ST07\\st07_a07.bgm",
    "stg_model\\ST07\\st07_a08.bgm",
    "stg_model\\ST07\\st07_a09.bgm",
    "stg_model\\ST07\\st07_a10.bgm",
    "stg_model\\ST07\\st07_a11.bgm",
    "stg_model\\ST07\\st07_a12.bgm",
    "stg_model\\ST07\\st07_a13.bgm",
};

DATA_SECTION const char *stage8MeshNames[] = {
    "stg_model\\ST08\\st08_a00.bgm",
    "stg_model\\ST08\\st08_a01.bgm",
    "stg_model\\ST08\\st08_a02.bgm",
    "stg_model\\ST08\\st08_a03_a04.bgm",
    "",
    "stg_model\\ST08\\st08_a05.bgm",
    "stg_model\\ST08\\st08_a06.bgm",
    "stg_model\\ST08\\st08_a07.bgm",
    "stg_model\\ST08\\st08_a08.bgm",
};

DATA_SECTION const char *stage9MeshNames[] = {
    "stg_model\\ST09\\st09_a00_a01_a02.bgm",
    "",
    "",
    "stg_model\\ST09\\st09_a03_a04_a05.bgm",
    "",
    "",
    "stg_model\\ST09\\st09_a06.bgm",
    "stg_model\\ST09\\st09_a07.bgm",
    "stg_model\\ST09\\st09_a08_a09.bgm",
    "",
    "stg_model\\ST14\\st14.bgm",
    "",
};

DATA_SECTION const char *stage10MeshNames[] = {
    "stg_model\\ST10\\st10.bgm",
};

DATA_SECTION const char *stage11MeshNames[] = {
    "stg_model\\ST11\\st11.bgm",
};

DATA_SECTION const char *stage12MeshNames[] = {
    "stg_model\\ST12\\st12.bgm",
};

DATA_SECTION const char *stage13MeshNames[] = {
    "stg_model\\ST13\\st13.bgm",
};

DATA_SECTION const char *stage14MeshNames[] = {
    "stg_model\\ST14\\st14.bgm",
};

DATA_SECTION const char *stage15MeshNames[] = {
    "stg_model\\ST15\\ST15.bgm",
};

DATA_SECTION const char *stage17MeshNames[] = {
    "stg_model\\ST17\\st17_a00_a01_a05.bgm",
    "",
    "stg_model\\ST17\\st17_a02_a04.bgm",
    "stg_model\\ST17\\st17_a03.bgm",
    "",
    "",
};

DATA_SECTION const char *stage18MeshNames[] = {
    "stg_model\\ST13\\st13.bgm",
};

DATA_SECTION const char *stage26MeshNames[] = {
    "stg_model\\ST26\\ana.bgm",
    "stg_model\\ST26\\mori.bgm",
    "stg_model\\ST26\\miseba.bgm",
};

DATA_SECTION const char *stage28MeshNames[] = {
    "",
    "",
    "stg_model\\ST00\\e3.bgm",
    "",
    "",
};

DATA_SECTION const char *stage29MeshNames[] = {
    "stg_model\\ST29\\st29_a00.bgm",
    "stg_model\\ST29\\st29_a01.bgm",
};

DATA_SECTION const char *stage30MeshNames[] = {
    "stg_model\\ST30\\st30.bgm",
    "",
    "",
    "",
    0,
};

DATA_SECTION const char **areaMeshNames[31] = {
    stage0MeshNames, stage1MeshNames, stage2MeshNames, stage3MeshNames,
    stage4MeshNames, stage5MeshNames, stage6MeshNames, stage7MeshNames,
    stage8MeshNames, stage9MeshNames, stage10MeshNames, stage11MeshNames,
    stage12MeshNames, stage13MeshNames, stage14MeshNames, stage15MeshNames,
    0, stage17MeshNames, stage18MeshNames, 0,
    stage10MeshNames, stage11MeshNames, stage12MeshNames, stage13MeshNames,
    stage14MeshNames, stage15MeshNames, stage26MeshNames, 0,
    stage28MeshNames, stage29MeshNames, stage30MeshNames,
};
