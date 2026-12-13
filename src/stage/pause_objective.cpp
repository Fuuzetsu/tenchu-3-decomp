#include "application.h"
#include "debug_text.h"
#include "linkage.h"
#include "pause.h"
#include "player_frame.h"
#include "save.h"
#include "settings.h"
#include "stage.h"
#include "stage_resources.h"

// Eight lines of single-byte text. Blank rows separate the four messages.
DATA_SECTION char cavernEnglish[] =
    "Destroy the wall that blocks the path.\0\0"
    "The box of explosives is in a prison cell.\0\0"
    "The wall is in the deepest area within the caverns.\0\0"
    "Use the explosives in front of the wall.\0";

DATA_SECTION char cavernFrench[] =
    "D\351truisez le mur bloquant le passage.\0\0"
    "La caisse d'explosifs est dans une cellule.\0\0"
    "Le mur se trouve au fond des grottes.\0\0"
    "Employez les explosifs devant le mur.\0";

DATA_SECTION char cavernGerman[] =
    "Sprengen Sie den Fels vor dem Durchgang.  \0\0"
    "Die Schachtel mit den Sprengs\344tzen ist in einer Zelle.\0\0"
    "Der Fels ist am tiefsten Punkt der Kaverne.\0\0"
    "Setzen Sie die Sprengs\344tze am Fels ein.\0";

DATA_SECTION char cavernItalian[] =
    "Distruggi il muro che blocca il percorso.\0\0"
    "La scatola di esplosivi \350 in una delle celle.\0\0"
    "Il muro \350 nell'area pi\371 profonda delle caverne.\0\0"
    "Usa l'esplosivo davanti al muro.\0";

DATA_SECTION char cavernSpanish[] =
    "Destruye el muro que bloquea el sendero.\0\0"
    "La caja de explosivos est\341 en una celda de la prisi\363n.\0\0"
    "El muro est\341 en lo m\341s profundo dentro de las cavernas.\0\0"
    "Usa los explosivos en frente a la pared.\0";

// Indices in the stage font. Each line ends with 0xffff.
DATA_SECTION unsigned short cavernJapanese[] = {
    27, 28, 2, 29, 30, 5, 6, 0xffff, 0xffff,
    7, 31, 32, 10, 13, 14, 15, 16, 33, 34, 35, 2, 36, 10, 37, 15, 38, 0xffff, 0xffff,
    7, 27, 28, 39, 40, 41, 42, 43, 44, 45, 46, 10, 20, 21, 0xffff, 0xffff,
    7, 27, 28, 45, 47, 10, 33, 34, 35, 2, 48, 49, 18, 6, 0xffff, 0xffff
};

int stage4FirstRouteAdvanced()
{
    if (stageLayout == 0 && stageEventIndex >= 2)
        return 1;
    return 0;
}

int stage4SecondRouteAdvanced()
{
    if (stageLayout == 1 && stageEventIndex >= 2)
        return 1;
    return 0;
}

int drawPauseObjective(unsigned flags)
{
    if (gameFlags & 0x2000000)
        return 0;
    if (gameFlags & SplitScreen)
        return 0;
    if (getGameMode() != InMission)
        return 0;
    if (inputCodes & FirstSkillMenu)
        return 0;
    if (currentStage == 28)
        return 0;
    if (pauseMessage[0] != 0xff && pauseMessage[1] != 0xfe) {
        if (getGameMode() == InMission && (inputCodes & FirstSkillMenu))
            setTextColor(0x20808080);
        setTextColor(0x80808080);
        if (stageLayout == 1 && currentStage == 4) {
            if (stage4SecondRouteAdvanced()) {
                const char *text;
                switch (gameLanguage) {
                default:
                case English: text = cavernEnglish; break;
                case French: text = cavernFrench; break;
                case German: text = cavernGerman; break;
                case Spanish: text = cavernSpanish; break;
                case Italian: text = cavernItalian; break;
                case Japanese:
                    drawWideMessageLines(cavernJapanese);
                    setTextColor(0x80808080);
                    return 0;
                }
                drawMessageLines(text);
            } else {
                if (gameLanguage == Japanese)
                    drawWideMessageLines((unsigned short *)pauseMessage);
                else
                    drawMessageLines((char *)pauseMessage);
            }
        } else {
            if (gameLanguage == Japanese)
                drawWideMessageLines((unsigned short *)pauseMessage);
            else
                drawMessageLines((char *)pauseMessage);
        }
        setTextColor(0x80808080);
    }
    return 0;
}

void updatePauseTask(void *data)
{
    Task *task = (Task *)data;
    drawPauseObjective(gameFlags);
}

int useAlternatePlayerMoves(Actor *player)
{
    int alternate = 0;
    if (progress.flags[1] & 1)
        alternate = 1;
    else if (currentStage == 4)
        alternate = stage4FirstRouteAdvanced();
    return alternate;
}
