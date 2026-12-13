#include "audio_api.h"
#include "block_pool.h"
#include "file_api.h"
#include "linkage.h"

extern "C" char *strcpy(char *dest, const char *src);
extern "C" int sprintf(char *out, const char *format, ...);

extern DATA_SECTION const int playerBankCount = 2;

bool inBankRange(const int &low, const int &value, const int &limit)
{
    return low <= value && value < limit;
}

// The archive and the directory can differ. Only scene voices use English2.
// Keep the separate language branches even where they produce the same names.
#define SELECT_LANGUAGE(formatBank, alternate)                            \
    switch (language) {                                                   \
    case 0: case 2: formatBank("Japan\\", musicFiles); break;             \
    case 6: formatBank(alternate, voiceFiles); break;                     \
    case 5: formatBank("English\\", voiceFiles); break;                   \
    case 1: case 3: case 4:                                               \
        formatBank("English\\", voiceFiles); break;                       \
    default: formatBank("Japan\\", musicFiles); break;                    \
    }

#define BANK_FILES(name)                                                  \
    sprintf(bankName, "%s.mlp", name);                                    \
    sprintf(indexFile, "%s.mls", name)

void GameAudio::loadStageBank(int stage, int character, int variant, int language)
{
    char bankName[256], directory[256], indexFile[256];

    stopBank(stageBank);
    stageIndex = ((const unsigned char *)stageBankIndices[character])[stage * 3 + variant];
    if (stageIndex >= 69)
        stageIndex = 0;
    if (stageMap) {
        resourcePool.release((void **)&stageMap);
        stageMap = 0;
    }
    mapFiles = 0;

#define STAGE_BANK(folder, archive)                                       \
    {                                                                     \
        char mapping[256];                                                \
        strcpy(directory, folder);                                        \
        BANK_FILES(stageBankNames[stageIndex]);                           \
        sprintf(mapping, "%s%s.ext", folder, stageBankNames[stageIndex]); \
        path = mapping;                                                   \
        mapFiles = archive;                                               \
    }
    SELECT_LANGUAGE(STAGE_BANK, "English\\")
#undef STAGE_BANK

    stageBank->open((AudioPath("z:\\") + directory).c_str(), directory, mapFiles,
                    bankName, indexFile);
}

void GameAudio::loadSceneBank(int cut, int stage, int character, int language)
{
    char bankName[256], directory[256], indexFile[256];

    stopBank(sceneBank);
    this->cut = cut;
    this->stage = stage;
    this->character = character;
    if (!inBankRange(0, this->cut, 7))
        this->cut = 0;
    if (!inBankRange(0, this->stage, 31))
        this->stage = 0;
    if (!inBankRange(0, this->character, 3))
        this->character = 0;
    MediaArchive *source = 0;

#define SCENE_BANK(folder, archive)                                       \
    sprintf(directory, "%s", folder);                                     \
    BANK_FILES(sceneBankNames[this->character][this->stage][this->cut]);  \
    source = archive
    SELECT_LANGUAGE(SCENE_BANK, "English2\\")
#undef SCENE_BANK

    sceneBank->open((AudioPath("z:\\") + directory).c_str(), directory, source,
                    bankName, indexFile);
}

void GameAudio::loadPlayerBank(int character, int player, int language)
{
    char bankName[256], directory[256], indexFile[256];

    for (int i = 0; i < 2; ++i)
        stopBank(playerBanks[i]);
    if (!inBankRange(0, player, playerBankCount))
        player = 0;

    if (character > 2) {
        switch (character) {
        case 86: playerBankIndex = 12; break;
        case 87: playerBankIndex = 11; break;
        case 90: playerBankIndex = 10; break;
        case 92: playerBankIndex = 7; break;
        case 93: playerBankIndex = 6; break;
        case 94: playerBankIndex = 8; break;
        case 96: playerBankIndex = 13; break;
        case 98: case 99: playerBankIndex = 4; break;
        case 100: playerBankIndex = 15; break;
        case 102: playerBankIndex = 5; break;
        case 95: case 103: playerBankIndex = 14; break;
        case 91: playerBankIndex = 9; break;
        case 101: playerBankIndex = 3; break;
        case 104: playerBankIndex = 16; break;
        case 105: playerBankIndex = 17; break;
        default: playerBankIndex = 0;
        }
    } else {
        playerBankIndex = character;
    }
    this->player = player;
    MediaArchive *source = 0;

#define PLAYER_BANK(folder, archive)                                      \
    strcpy(directory, folder);                                            \
    BANK_FILES(playerBankNames[playerBankIndex]);                         \
    source = archive
    SELECT_LANGUAGE(PLAYER_BANK, "English\\")
#undef PLAYER_BANK

    playerBanks[this->player]->open((AudioPath("z:\\") + directory).c_str(), directory, source,
                              bankName, indexFile);
}

void GameAudio::clearBankCache()
{
    clearBankDirectory("z:\\English\\");
    clearBankDirectory("z:\\English2\\");
    clearBankDirectory("z:\\Japan\\");
}

void GameAudio::clearBankDirectory(const char *directory)
{
    FindData found;
    char name[264], fileName[264];

    sprintf(name, "%s*.*", directory);
    int search = FindFirstFileA(name, &found);
    if (search != InvalidHandle) {
        do {
            sprintf(fileName, "%s%s", directory, found.name);
            DeleteFileA(fileName);
        } while (FindNextFileA(search, &found));
        CloseHandle(search);
    }
}
