#pragma once

#include "archive.h"
#include "sprite.h"
#include "task.h"

struct SceneFile {
    const char *path;
    unsigned size;
};

enum { Rikimaru, Ayame, Tesshu };
enum { Japanese, English, French, German, Spanish, Italian };

extern unsigned short gameLanguage;
enum MessageLayout { VerticalText, HorizontalText };
extern SpriteLayout gameOverLayouts[2][3][7];
extern SceneFile rikimaruFiles[8], ayameFiles[6], tesshuFiles[6];
extern ArchiveEntry rikimaruAssets[6][3], ayameAssets[6][4], tesshuAssets[6][9];

Task *showGameOverMessage(int character, int delay, unsigned char *finished);
Task *startGameOver(int *result);
Task *startRikimaruScene(int *result);
Task *startAyameScene(int *result);
Task *startTesshuScene(int *result);
