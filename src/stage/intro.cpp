#include "stage_transition.h"
#include "audio.h"
#include "continue.h"
#include "controller.h"
#include "linkage.h"
#include "stage.h"
#include "stage_resources.h"

DATA_SECTION StageIntro *selectedIntro = 0;

DATA_SECTION StageIntro missionIntros[10][3] = {
    {{0, 0, FromWhite, 0, 0}, {1, 120, FromBlack, 0, 1}, {1, 120, FromWhite, 0, 1}},
    {{0, 0, FromWhite, 0, 0}, {1, 120, FromWhite, 3, 1}, {0, 0, FromWhite, 0, 0}},
    {{0, 0, FromWhite, 0, 0}, {1, 120, FromWhite, 8, 1}, {1, 120, FromWhite, 8, 1}},
    {{0, 60, FromWhite, 0, 0}, {1, 120, FromBlack, 7, 1}, {1, 120, FromBlack, 7, 1}},
    {{1, 120, FromBlack, 9, 1}, {0, 120, FromBlack, 0, 0}, {0, 0, FromBlack, 0, 0}},
    {{0, 0, FromBlack, 0, 0}, {1, 120, FromBlack, 18, 1}, {1, 120, FromBlack, 18, 1}},
    {{1, 120, FromBlack, 20, 1}, {1, 120, FromBlack, 1, 1}, {1, 120, FromBlack, 1, 1}},
    {{1, 120, FromBlack, 21, 1}, {0, 0, FromBlack, 0, 0}, {1, 120, FromBlack, 21, 1}},
    {{1, 120, FromBlack, 31, 1}, {1, 120, FromBlack, 31, 1}, {1, 120, FromBlack, 31, 1}},
    {{1, 120, FromBlack, 31, 1}, {1, 120, FromBlack, 31, 1}, {1, 120, FromBlack, 31, 1}},
};

DATA_SECTION StageIntro bonusIntros[2][3] = {
    {{1, 120, FromBlack, 64, 1}, {0, 0, FromBlack, 64, 0}, {1, 120, FromBlack, 64, 1}},
    {{0, 0, FromBlack, 65, 0}, {1, 120, FromBlack, 65, 1}, {1, 120, FromBlack, 65, 1}},
};

DATA_SECTION StageIntro otherIntros[19] = {
    {1, 120, FromBlack, 31, 1},
    {1, 120, FromBlack, 31, 1},
    {1, 120, FromBlack, 9, 1},
    {1, 120, FromBlack, 0, 1},
    {1, 120, FromBlack, 3, 1},
    {1, 120, FromBlack, 8, 1},
    {1, 120, FromBlack, 0, 1},
    {1, 120, FromWhite, 27, 1},
    {1, 120, FromBlack, 3, 1},
    {1, 120, FromBlack, 3, 1},
    {1, 120, FromBlack, 31, 1},
    {1, 120, FromBlack, 1, 1},
    {1, 120, FromBlack, 9, 1},
    {1, 120, FromBlack, 0, 1},
    {1, 120, FromBlack, 3, 1},
    {1, 120, FromBlack, 8, 1},
    {0, 0, FromBlack, 0, 0},
    {0, 0, FromBlack, 0, 0},
    {1, 120, FromBlack, 0, 1},
};

// The caller runs selection, music preparation and playback in
// separate steps. A disabled intro keeps the controls locked.
int startStageIntro(int step)
{
    int layout;
    switch (step) {
    case 0:
        if (stageLayout > 2)
            layout = 0;
        else
            layout = stageLayout;
        if (currentStage > 9) {
            if (currentStage == 26) {
                if (!stageLayout)
                    selectedIntro = &otherIntros[currentStage - 10];
                else
                    selectedIntro = &otherIntros[currentStage - 9];
            } else if (currentStage >= 29) {
                selectedIntro = &bonusIntros[currentStage - 29][layout];
            } else {
                selectedIntro = &otherIntros[currentStage - 10];
            }
        } else {
            selectedIntro = &missionIntros[currentStage][layout];
        }
        if (!selectedIntro->fade) {
            setPlayerControlLock(1);
            controllerFlags = 1;
            return 1;
        }
        startFade(selectedIntro->frames, selectedIntro->mode);
        controllerFlags = 0;
        return 1;
    case 1:
        if (!selectedIntro->music)
            return 1;
        if (loadLoopingMusic(selectedIntro->track))
            return 1;
        break;
    case 2:
        if (!selectedIntro->music)
            return 1;
        if (playMusic(selectedIntro->track))
            return 1;
    }
    return 0;
}
