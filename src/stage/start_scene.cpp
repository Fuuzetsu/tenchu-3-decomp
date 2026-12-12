#include "stage_control.h"

int startStageScene(int stage)
{
    int ready;
    switch (stage) {
    case 0:             ready = startStage0(); break;
    case 1:             ready = startStage1(); break;
    case 2:             ready = startStage2(); break;
    case 3:             ready = startStage3(); break;
    case 4:             ready = startStage4(); break;
    case 5:             ready = startStage5(); break;
    case 6:             ready = startStage6(); break;
    case 7:             ready = startStage7(); break;
    case 8:             ready = startStage8(); break;
    case 9:             ready = startStage9(); break;
    case 10: case 20:   ready = startSingleArea(); break;
    case 11: case 21:   ready = startSingleArea(); break;
    case 12: case 22:   ready = startStage12(); break;
    case 13: case 23:   ready = startStage13(); break;
    case 14: case 24:   ready = startSingleArea(); break;
    case 15: case 25:   ready = startSingleArea(); break;
    case 16:            ready = startStage0(); break;
    case 17:            ready = startStage17(); break;
    case 18:            ready = startStage18(); break;
    case 26:            ready = startStage26(); break;
    case 28:            ready = startStage0(); break;
    case 29:            ready = startStage29(); break;
    case 30:            ready = startStage30(); break;
    default: ready = 0; break;
    }
    return ready;
}
