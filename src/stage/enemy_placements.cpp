#include "enemy_data.h"
#include "linkage.h"
#include "stage.h"
#include "stage_resources.h"

// Commands use frames and degrees. Each XZ step spans ten world units.
// A point can be a movement destination without being a restart point.
#define MOVE_TO(x, z, frames)        {5, 0, 0, frames, HasPosition, x, z}
#define PASS_THROUGH(x, z, frames)   {5, 0, 0, frames, 0, x, z}
#define FACE(angle, side, frames)    {8, angle, side, frames}
#define TIMED_ACTION(action, frames) {action, 0, 0, frames}
#define REPEAT_FROM(index)           {38, index, 0, 0, EndOfScript}

DATA_SECTION EnemyCommand stage17Route0[] = {
    MOVE_TO(250, -710, 10),
    FACE(315, 0, 120),
    FACE(0, 0, 10),
    MOVE_TO(250, -760, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 10),
    MOVE_TO(250, -738, 10),
    FACE(315, 0, 180),
    FACE(180, 0, 10),
    MOVE_TO(250, -626, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 120),
    TIMED_ACTION(6, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route1[] = {
    MOVE_TO(446, -692, 10),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 10),
    MOVE_TO(446, -664, 10),
    FACE(45, 0, 120),
    FACE(180, 0, 10),
    MOVE_TO(446, -625, 10),
    FACE(90, 0, 10),
    MOVE_TO(370, -625, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 120),
    MOVE_TO(400, -625, 10),
    FACE(45, 0, 120),
    FACE(315, 0, 180),
    FACE(270, 0, 10),
    MOVE_TO(446, -625, 10),
    FACE(0, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route2[] = {
    MOVE_TO(203, -649, 10),
    FACE(315, 0, 180),
    FACE(0, 0, 10),
    MOVE_TO(203, -676, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 10),
    MOVE_TO(161, -676, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 60),
    TIMED_ACTION(6, 60),
    MOVE_TO(203, -676, 10),
    FACE(180, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route3[] = {
    MOVE_TO(118, -730, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    MOVE_TO(160, -730, 10),
    FACE(135, 0, 120),
    FACE(270, 0, 10),
    MOVE_TO(184, -730, 10),
    FACE(225, 0, 180),
    FACE(90, 0, 10),
    MOVE_TO(170, -730, 10),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route4[] = {
    MOVE_TO(116, -795, 10),
    FACE(90, 0, 180),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 180),
    FACE(135, 0, 240),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(135, 0, 120),
    TIMED_ACTION(6, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route5[] = {
    MOVE_TO(66, -526, 10),
    FACE(0, 0, 180),
    MOVE_TO(66, -583, 10),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 10),
    MOVE_TO(66, -557, 10),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route6[] = {
    MOVE_TO(233, -440, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 180),
    FACE(90, 0, 120),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route7[] = {
    MOVE_TO(180, -372, 10),
    FACE(0, 0, 10),
    MOVE_TO(180, -443, 10),
    FACE(0, 0, 120),
    FACE(180, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route8[] = {
    MOVE_TO(146, -320, 10),
    FACE(270, 0, 10),
    MOVE_TO(242, -320, 10),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route9[] = {
    MOVE_TO(220, -266, 10),
    FACE(225, 0, 180),
    TIMED_ACTION(2, 60),
    FACE(225, 0, 240),
    TIMED_ACTION(2, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route10[] = {
    MOVE_TO(182, -129, 10),
    FACE(270, 0, 10),
    MOVE_TO(214, -129, 10),
    FACE(315, 0, 180),
    FACE(90, 0, 10),
    MOVE_TO(182, -129, 10),
    FACE(270, 0, 10),
    TIMED_ACTION(2, 60),
    MOVE_TO(214, -129, 10),
    FACE(315, 0, 180),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage17Route11[] = {
    MOVE_TO(1173, -245, 10),
    FACE(270, 0, 30),
    MOVE_TO(1212, -245, 10),
    FACE(90, 0, 30),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage17Scripts[][2] = {
    {stage17Route0, 0},
    {stage17Route1, 0},
    {stage17Route2, 0},
    {stage17Route3, 0},
    {stage17Route4, 0},
    {stage17Route5, 0},
    {stage17Route6, 0},
    {stage17Route7, 0},
    {stage17Route8, 0},
    {stage17Route9, 0},
    {stage17Route10, 0},
    {stage17Route11, 0},
};

DATA_SECTION EnemyPlacement stage17Enemies[] = {
    {45, 22, 0, 0, 0, 0x297, 0, {0, 0, 0, 1}, 7, {}, 2, 1, 32, -5, 0},
    {81, 53, 0, 0, 0, 0x297, 0, {0, 0, 0, 1}, 7, {}, 3, 1, 32, -5, 0},
    {82, 54, 0, 0, 0, 0x297, 0, {0, 0, 0, 1}, 7, {}, 4, 1, 32, -5, 0},
    {81, 53, 0, 0, 315, 0x7, 0, {2500, -541, -7100, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[0]},
    {82, 54, 0, 0, 0, 0x7, 0, {4460, -705, -6920, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[1]},
    {81, 53, 0, 0, 225, 0x7, 0, {2030, -705, -6490, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[2]},
    {82, 54, 0, 0, 270, 0x7, 0, {1180, -704, -7300, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[3]},
    {81, 53, 0, 0, 90, 0x7, 0, {1160, 0, -7950, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[4]},
    {81, 53, 0, 0, 0, 0x7, 0, {660, 0, -5260, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[5]},
    {82, 54, 0, 0, 90, 0x7, 0, {2330, -701, -4400, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[6]},
    {81, 53, 0, 0, 0, 0x7, 0, {1800, -701, -3720, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[7]},
    {82, 54, 0, 0, 270, 0x7, 0, {1460, -701, -3200, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[8]},
    {82, 54, 0, 0, 225, 0x7, 0, {2200, -700, -2660, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[9]},
    {81, 53, 0, 0, 270, 0x7, 0, {1820, -700, -1290, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[10]},
    {81, 53, 0, 0, 270, 0x7, 0, {11730, 0, -2450, 1}, 7, {}, 0, 0, 0, 0, stage17Scripts[11]},
};

// This additional set follows the stage 17 routes. No stage in the
// placement switch selects it directly.
DATA_SECTION EnemyCommand unassignedRoute0[] = {
    MOVE_TO(591, -120, 10),
    FACE(225, 0, 180),
    FACE(315, 0, 120),
    TIMED_ACTION(2, 60),
    FACE(225, 0, 180),
    FACE(315, 0, 180),
    FACE(225, 0, 180),
    FACE(315, 0, 180),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand unassignedRoute1[] = {
    MOVE_TO(178, -207, 10),
    FACE(270, 0, 30),
    MOVE_TO(229, -205, 1),
    FACE(0, 0, 1),
    MOVE_TO(229, -247, 60),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 60),
    MOVE_TO(229, -175, 60),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 60),
    REPEAT_FROM(4),
};

DATA_SECTION EnemyCommand unassignedRoute2[] = {
    MOVE_TO(389, -212, 60),
    FACE(180, 0, 60),
    MOVE_TO(389, -65, 60),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 60),
    MOVE_TO(280, -65, 10),
    FACE(45, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 60),
    MOVE_TO(426, -65, 60),
    FACE(0, 0, 60),
    MOVE_TO(426, -108, 10),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 60),
    MOVE_TO(426, -212, 60),
    FACE(90, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand unassignedRoute3[] = {
    MOVE_TO(163, -225, 60),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 60),
    MOVE_TO(94, -225, 60),
    FACE(180, 0, 60),
    MOVE_TO(94, -125, 60),
    FACE(270, 0, 60),
    MOVE_TO(136, -125, 60),
    FACE(180, 0, 60),
    MOVE_TO(136, -62, 60),
    FACE(270, 0, 60),
    MOVE_TO(227, -62, 60),
    FACE(270, 0, 10),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 60),
    MOVE_TO(136, -62, 60),
    FACE(135, 0, 60),
    TIMED_ACTION(6, 120),
    FACE(0, 0, 60),
    MOVE_TO(136, -125, 60),
    FACE(90, 0, 60),
    MOVE_TO(94, -125, 60),
    FACE(0, 0, 60),
    MOVE_TO(94, -225, 60),
    FACE(270, 0, 60),
    MOVE_TO(135, -225, 10),
    FACE(315, 0, 120),
    FACE(270, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand unassignedRoute4[] = {
    MOVE_TO(275, -345, 60),
    FACE(90, 0, 60),
    MOVE_TO(198, -345, 60),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 60),
    MOVE_TO(118, -345, 60),
    FACE(0, 0, 60),
    MOVE_TO(118, -378, 60),
    FACE(270, 0, 60),
    MOVE_TO(275, -378, 60),
    FACE(180, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand unassignedRoute5[] = {
    MOVE_TO(67, -252, 10),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 60),
    MOVE_TO(67, -128, 60),
    FACE(90, 0, 60),
    MOVE_TO(24, -128, 60),
    FACE(0, 0, 60),
    MOVE_TO(24, -314, 60),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 60),
    MOVE_TO(24, -128, 60),
    FACE(270, 0, 60),
    MOVE_TO(67, -128, 60),
    FACE(0, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand unassignedRoute6[] = {
    MOVE_TO(152, -513, 60),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 60),
    MOVE_TO(91, -513, 10),
    FACE(135, 0, 120),
    FACE(90, 0, 10),
    MOVE_TO(16, -513, 60),
    FACE(180, 0, 60),
    MOVE_TO(16, -395, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 60),
    MOVE_TO(16, -513, 60),
    FACE(270, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *unassignedScripts[][2] = {
    {unassignedRoute0, 0},
    {unassignedRoute1, 0},
    {unassignedRoute2, 0},
    {unassignedRoute3, 0},
    {unassignedRoute4, 0},
    {unassignedRoute5, 0},
    {unassignedRoute6, 0},
};

DATA_SECTION EnemyPlacement unassignedEnemies[] = {
    {41, 14, 0, 0, 0, 0x297, 0, {0, 0, 0, 1}, 7, {}, 2, 1, 32, -5, 0},
    {111, 76, 0, 0, 225, 0x28b, 1000, {5910, -1400, -1200, 1}, 7, {10048, 0, 0, 0}, 0, 0, 240, -1040, unassignedScripts[0]},
    {111, 70, 1, 1, 45, 0x28b, 1000, {1790, -1300, -2070, 1}, 7, {}, 0, 0, 240, -1040, unassignedScripts[1]},
    {54, 31, 0, 0, 180, 0x28b, 1000, {3890, -1300, -2120, 1}, 7, {10005, 10005, 10005, 0}, 0, 0, 240, -1040, unassignedScripts[2]},
    {111, 70, 0, 1, 225, 0x28b, 1000, {1630, -1300, -2250, 1}, 7, {}, 0, 0, 240, -1040, unassignedScripts[3]},
    {111, 76, 0, 0, 90, 0x28b, 1000, {2750, -1300, -3450, 1}, 7, {10048, 0, 0, 0}, 0, 0, 240, -1040, unassignedScripts[4]},
    {111, 76, 0, 0, 0, 0x28b, 1000, {670, -1300, -2520, 1}, 7, {10048, 0, 0, 0}, 0, 0, 240, -1040, unassignedScripts[5]},
    {54, 31, 0, 0, 0, 0x28b, 1000, {1520, -1000, -5130, 1}, 7, {10005, 10005, 10005, 0}, 0, 0, 240, -1040, unassignedScripts[6]},
};

DATA_SECTION EnemyPlacement stage12Enemies[] = {
    {26, 9, 0, 0, 225, 0x294, 0, {3511, -1115, -3357, 1}, 7, {}, 0, 0, 23, -73, 0},
    {56, 33, 0, 0, 225, 0x294, 0, {3386.8f, -1123.6f, -4466.4f, 1}, 7, {}, 0, 0, 23, -73, 0},
    {53, 29, 0, 0, 0, 0x297, 0, {4767.2f, -1220.2f, -2763.6f, 1}, 7, {}, 0, 0, 32, -5, 0},
    {52, 29, 0, 0, 0, 0x297, 0, {4193.7f, -1218, -2776.5f, 1}, 7, {}, 0, 0, 38, -5, 0},
    {53, 29, 0, 0, 315, 0x284, 0, {2757, -1594, -2965.6f, 1}, 7, {}, 0, 0, 32, -113, 0},
    {52, 29, 0, 0, 270, 0x295, 0, {4252, -1115, -3868, 1}, 7, {}, 0, 0, 52, -58, 0},
    {52, 29, 0, 0, 315, 0x297, 0, {3618, -1115, -4064, 1}, 7, {}, 0, 0, 61, -88, 0},
    {52, 29, 0, 0, 180, 0x295, 0, {3511, -1115, -3357, 1}, 7, {}, 0, 0, 24, -93, 0},
    {53, 29, 0, 0, 0, 0x295, 0, {2416, -1129, -3904, 1}, 7, {}, 0, 0, 50, -21, 0},
    {56, 33, 0, 0, 270, 0x295, 0, {3712, -1120, -4583, 1}, 7, {}, 0, 0, 50, -21, 0},
    {55, 32, 0, 0, 0, 0x295, 0, {4076, -1185, -3245, 1}, 7, {}, 0, 0, 23, -73, 0},
    {52, 29, 0, 0, 270, 0x295, 0, {3450, -1167, -2700, 1}, 7, {}, 0, 0, 23, -4, 0},
    {55, 32, 0, 0, 0, 0x295, 0, {10027, -1657, -4804, 1}, 7, {}, 0, 0, 37, -75, 0},
    {52, 29, 0, 0, 270, 0x295, 0, {10113, -1664, -6224, 1}, 7, {}, 0, 0, 52, -58, 0},
    {52, 29, 0, 0, 0, 0x295, 0, {12249, -1197, -5759, 1}, 7, {}, 0, 0, 52, -58, 0},
    {52, 29, 0, 0, 45, 0x295, 0, {13738, -1133, -4852, 1}, 7, {}, 0, 0, 23, -4, 0},
    {55, 32, 0, 0, 0, 0x295, 0, {14265, -1185, -3822, 1}, 7, {}, 0, 0, 37, -75, 0},
    {52, 29, 0, 0, 270, 0x295, 0, {12249, -1590, -3298, 1}, 7, {}, 0, 0, 52, -58, 0},
    {52, 29, 0, 0, 0, 0x295, 0, {14470, -1114, -2410, 1}, 7, {}, 0, 0, 23, -4, 0},
};

DATA_SECTION EnemyPlacement stage13Enemies[] = {
    {46, 23, 0, 0, 0, 0x297, 0, {4260, -604, -4151, 1}, 7, {}, 0, 0, 32, -5, 0},
    {48, 25, 0, 0, 90, 0x297, 0, {4000, -300, -2460, 1}, 7, {}, 0, 0, 38, -5, 0},
    {46, 23, 0, 0, 0, 0x297, 0, {4260, -300, -370, 1}, 7, {}, 0, 0, 32, -113, 0},
    {46, 23, 0, 0, 0, 0x297, 0, {2429, -300, -637, 1}, 7, {}, 0, 0, 32, -5, 0},
    {48, 25, 0, 0, 0, 0x297, 0, {1004, -300, -2905, 1}, 7, {}, 0, 0, 38, -5, 0},
    {46, 23, 0, 0, 180, 0x297, 0, {1076, -300, -5243, 1}, 7, {}, 0, 0, 32, -113, 0},
};

DATA_SECTION EnemyPlacement stage14Enemies[] = {
    {46, 23, 0, 0, 0, 0x297, 0, {3122, -804, -1391, 1}, 7, {}, 0, 0, 32, -5, 0},
    {48, 25, 0, 0, 0, 0x297, 0, {5042, -502, -2707, 1}, 7, {}, 0, 0, 38, -5, 0},
    {46, 23, 0, 0, 180, 0x297, 0, {4051, -804, -4772, 1}, 7, {}, 0, 0, 32, -113, 0},
    {46, 23, 0, 0, 0, 0x297, 0, {2497, -502, -5599, 1}, 7, {}, 0, 0, 32, -5, 0},
    {48, 25, 0, 0, 0, 0x297, 0, {3402, -805, -1893, 1}, 7, {}, 0, 0, 38, -5, 0},
};

DATA_SECTION EnemyPlacement stage15Enemies[] = {
    {46, 23, 0, 0, 0, 0x297, 0, {1559, 0, -1480, 1}, 7, {}, 0, 0, 32, -5, 0},
    {48, 25, 0, 0, 0, 0x297, 0, {2164, -701, -1396, 1}, 7, {}, 0, 0, 38, -5, 0},
    {47, 24, 0, 0, 0, 0x297, 0, {630, -102, -2462, 1}, 7, {}, 0, 0, 32, -113, 0},
    {46, 23, 0, 0, 0, 0x297, 0, {3785, -100, -3255, 1}, 7, {}, 0, 0, 32, -5, 0},
    {46, 23, 0, 0, 0, 0x297, 0, {3197, 0, -1126, 1}, 7, {}, 0, 0, 32, -5, 0},
};

DATA_SECTION EnemyCommand stage16Route0[] = {
    {39, 1, 6, -700, HasPosition, 1114, -493},  // Conditional jump on height.
    FACE(180, 1, 10),
    PASS_THROUGH(1106, -416, 180),
    FACE(90, 1, 10),
    PASS_THROUGH(1083, -412, 10),
    FACE(45, 1, 10),
    MOVE_TO(1065, -458, 120),
    FACE(180, 1, 240),
    FACE(315, 2, 60),
    TIMED_ACTION(2, 120),
    FACE(90, 1, 60),
    MOVE_TO(1011, -458, 0),
    FACE(180, 2, 60),
    TIMED_ACTION(2, 120),
    FACE(270, 2, 60),
    REPEAT_FROM(6),
};

DATA_SECTION EnemyCommand stage16Route1[] = {
    MOVE_TO(1342, -371, 0),
    FACE(45, 2, 60),
    MOVE_TO(1311, -403, 0),
    FACE(180, 2, 60),
    MOVE_TO(1308, -353, 0),
    FACE(225, 2, 60),
    MOVE_TO(1353, -398, 0),
    FACE(0, 2, 60),
    MOVE_TO(1299, -385, 0),
    FACE(135, 2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage16Route2[] = {
    FACE(225, 2, 10),
    MOVE_TO(1158, -476, 60),
    FACE(0, 1, 180),
    FACE(45, 2, 60),
    MOVE_TO(1130, -493, 60),
    TIMED_ACTION(2, 60),
    FACE(225, 2, 180),
    MOVE_TO(1181, -466, 60),
    FACE(0, 2, 240),
    FACE(270, 1, 240),
    FACE(45, 2, 240),
    REPEAT_FROM(1),
};

DATA_SECTION EnemyCommand stage16Route3[] = {
    MOVE_TO(1300, -616, 60),
    FACE(180, 0, 120),
    TIMED_ACTION(2, 120),
    FACE(90, 1, 60),
    MOVE_TO(1200, -616, 60),
    FACE(45, 0, 60),
    TIMED_ACTION(2, 120),
    FACE(180, 2, 180),
    FACE(270, 2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage16Route4[] = {
    MOVE_TO(1164, -684, 0),
    FACE(180, 2, 240),
    FACE(0, 1, 60),
    MOVE_TO(1176, -713, 0),
    FACE(180, 2, 240),
    FACE(135, 1, 180),
    FACE(180, 2, 240),
    FACE(135, 1, 60),
    MOVE_TO(1124, -640, 0),
    FACE(225, 2, 240),
    FACE(315, 2, 180),
    FACE(180, 1, 240),
    FACE(225, 2, 60),
    MOVE_TO(1164, -623, 0),
    FACE(135, 1, 240),
    FACE(0, 1, 240),
    FACE(180, 2, 180),
    FACE(270, 2, 240),
    FACE(0, 2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage16Route5[] = {
    MOVE_TO(1380, -697, 120),
    FACE(180, 0, 60),
    FACE(90, 1, 60),
    MOVE_TO(1335, -697, 120),
    FACE(180, 0, 60),
    FACE(270, 2, 60),
    MOVE_TO(1380, -697, 10),
    TIMED_ACTION(6, 60),
    FACE(180, 0, 60),
    FACE(90, 1, 60),
    MOVE_TO(1335, -697, 120),
    FACE(180, 0, 60),
    FACE(270, 2, 60),
    MOVE_TO(1380, -697, 120),
    FACE(180, 0, 60),
    FACE(90, 1, 60),
    MOVE_TO(1335, -697, 120),
    FACE(180, 0, 60),
    FACE(270, 2, 60),
    MOVE_TO(1350, -697, 60),
    FACE(180, 0, 60),
    FACE(90, 1, 120),
    FACE(270, 2, 60),
    REPEAT_FROM(0),
};

// Present in the route table but unreferenced by the placements below.
DATA_SECTION EnemyCommand stage16Route6[] = {
    MOVE_TO(1337, -713, 0),
    FACE(90, 1, 180),
    FACE(225, 2, 180),
    FACE(135, 1, 60),
    TIMED_ACTION(2, 60),
    FACE(225, 2, 120),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage16Scripts[][2] = {
    {stage16Route0, 0},
    {stage16Route1, 0},
    {stage16Route2, 0},
    {stage16Route3, 0},
    {stage16Route4, 0},
    {stage16Route5, 0},
    {stage16Route6, 0},
};

DATA_SECTION EnemyPlacement stage16Enemies[] = {
    {44, 16, 0, 0, 0, 0x287, 0, {0, 0, 0, 1}, 7, {}, 2, 1, 320, -50, 0},
    {46, 61, 0, 0, 0, 0x287, 0, {0, 0, 0, 1}, 7, {}, 3, 1, 380, -50, 0},
    {46, 61, 0, 0, 0, 0x287, 0, {0, 0, 0, 1}, 7, {}, 4, 1, 380, -50, 0},
    {8, 2, 0, 0, 0, 0x297, 0, {0, 0, 0, 1}, 7, {}, 5, 1, 52, -58, 0},
    {46, 61, 0, 0, 0, 0x287, 0, {0, 0, 0, 1}, 7, {}, 6, 1, 380, -50, 0},
    {48, 60, 0, 1, 270, 0x287, 0, {11140, -400, -4930, 1}, 7, {}, 0, 0, 320, -50, stage16Scripts[0]},
    {67, 43, 0, 0, 45, 0x286, 0, {13420, -400, -3710, 1}, 7, {}, 0, 0, 320, -50, stage16Scripts[1]},
    {46, 60, 1, 1, 90, 0x287, 0, {11620, -400, -4770, 1}, 7, {}, 0, 0, 320, -50, stage16Scripts[2]},
    {9, 3, 0, 0, 0, 0x287, 0, {13000, -100, -6160, 1}, 7, {}, 0, 0, 320, -50, stage16Scripts[3]},
    {39, 21, 0, 0, 0, 0x287, 0, {11640, -100, -6840, 1}, 7, {}, 0, 0, 320, -50, stage16Scripts[4]},
    {47, 24, 0, 0, 90, 0x287, 0, {13800, -400, -6970, 1}, 7, {}, 0, 0, 320, -50, stage16Scripts[5]},
    {46, 23, 0, 0, 0, 0x297, 1000, {0, 0, 0, 1}, 7, {}, 0, 0, 0, 0, 0},
};

DATA_SECTION EnemyCommand stage20Route0[] = {
    MOVE_TO(198, -85, 10),
    FACE(270, 0, 120),
    FACE(45, 0, 10),
    MOVE_TO(138, -105, 10),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(225, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route1[] = {
    PASS_THROUGH(48, -125, 10),
    FACE(0, 0, 10),
    MOVE_TO(48, -237, 10),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 120),
    FACE(180, 0, 10),
    MOVE_TO(48, -125, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route2[] = {
    MOVE_TO(156, -400, 10),
    FACE(135, 0, 180),
    FACE(45, 0, 120),
    FACE(90, 0, 10),
    MOVE_TO(97, -400, 10),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 120),
    MOVE_TO(97, -358, 10),
    FACE(135, 0, 120),
    FACE(225, 0, 120),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    MOVE_TO(97, -400, 10),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route3[] = {
    MOVE_TO(246, -263, 10),
    FACE(135, 0, 120),
    FACE(0, 0, 10),
    MOVE_TO(246, -341, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    MOVE_TO(246, -263, 10),
    FACE(315, 0, 120),
    FACE(135, 0, 10),
    MOVE_TO(191, -231, 10),
    FACE(90, 0, 120),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(135, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route4[] = {
    MOVE_TO(320, -230, 10),
    FACE(45, 0, 120),
    FACE(270, 0, 10),
    MOVE_TO(340, -230, 10),
    FACE(45, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 120),
    MOVE_TO(360, -230, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route5[] = {
    MOVE_TO(280, -450, 10),
    FACE(135, 0, 180),
    FACE(225, 0, 180),
    FACE(135, 0, 180),
    FACE(225, 0, 180),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route6[] = {
    MOVE_TO(564, -196, 10),
    FACE(45, 0, 120),
    FACE(0, 0, 10),
    MOVE_TO(564, -263, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 10),
    MOVE_TO(564, -243, 10),
    FACE(45, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route7[] = {
    MOVE_TO(469, -22, 10),
    FACE(315, 0, 180),
    FACE(270, 0, 300),
    FACE(315, 0, 180),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 180),
    FACE(90, 0, 120),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage20Route8[] = {
    MOVE_TO(459, -87, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    MOVE_TO(506, -87, 10),
    FACE(225, 0, 120),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage20Scripts[][2] = {
    {stage20Route0, 0},
    {stage20Route1, 0},
    {stage20Route2, 0},
    {stage20Route3, 0},
    {stage20Route4, 0},
    {stage20Route5, 0},
    {stage20Route6, 0},
    {stage20Route7, 0},
    {stage20Route8, 0},
};

DATA_SECTION EnemyPlacement stage20Enemies[] = {
    {64, 40, 0, 0, 90, 0x7, 0, {1980, -1000, -850, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[0]},
    {56, 33, 0, 0, 0, 0x7, 0, {480, -1500, -1250, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[1]},
    {71, 46, 0, 0, 90, 0x7, 0, {1560, -1000, -4000, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[2]},
    {64, 40, 0, 0, 135, 0x7, 0, {2460, -600, -2630, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[3]},
    {71, 46, 0, 0, 45, 0x7, 0, {3160, -600, -2300, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[4]},
    {55, 32, 0, 0, 135, 0x7, 0, {2800, -1200, -4500, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[5]},
    {64, 40, 0, 0, 45, 0x7, 0, {5640, -400, -1960, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[6]},
    {55, 32, 0, 0, 225, 0x7, 0, {4690, -400, -220, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[7]},
    {71, 46, 0, 0, 270, 0x7, 0, {4590, -1100, -870, 1}, 7, {}, 0, 0, 0, 0, stage20Scripts[8]},
};

DATA_SECTION EnemyPlacement stage21Enemies[] = {
    {33, 18, 0, 0, 90, 0x297, 1000, {2750, -1030, -1080, 1}, 7, {}, 0, 0, 0, 0, 0},
    {44, 16, 0, 0, 90, 0x297, 1000, {2750, -1000, -1650, 1}, 7, {}, 0, 0, 0, 0, 0},
    {30, 13, 0, 0, 90, 0x297, 1000, {2750, -1030, -1080, 1}, 7, {}, 0, 0, 0, 0, 0},
    {41, 14, 0, 0, 90, 0x297, 1000, {2750, -1000, -1650, 1}, 7, {}, 0, 0, 0, 0, 0},
    {29, 12, 0, 0, 90, 0x297, 1000, {2750, -1030, -1080, 1}, 7, {}, 0, 0, 0, 0, 0},
    {83, 55, 0, 0, 90, 0x297, 1000, {2750, -1000, -1650, 1}, 7, {}, 0, 0, 0, 0, 0},
    {25, 8, 0, 0, 90, 0x297, 1000, {2750, -1030, -1080, 1}, 7, {}, 0, 0, 0, 0, 0},
    {27, 10, 0, 0, 90, 0x297, 1000, {2750, -1030, -1650, 1}, 7, {}, 0, 0, 0, 0, 0},
    {42, 5, 0, 0, 90, 0x297, 1000, {2750, -1030, -1080, 1}, 7, {}, 0, 0, 0, 0, 0},
    {43, 6, 0, 0, 90, 0x297, 1000, {2750, -1000, -1650, 1}, 7, {}, 0, 0, 0, 0, 0},
};

DATA_SECTION EnemyCommand stage22Route0[] = {
    MOVE_TO(449, -226, 10),
    FACE(90, 0, 10),
    FACE(270, 0, 10),
    MOVE_TO(508, -226, 10),
    FACE(45, 0, 120),
    FACE(270, 0, 10),
    MOVE_TO(547, -226, 10),
    FACE(270, 0, 60),
    FACE(0, 0, 180),
    FACE(90, 0, 10),
    MOVE_TO(503, -226, 10),
    FACE(225, 0, 180),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route1[] = {
    MOVE_TO(586, -279, 10),
    FACE(180, 0, 10),
    MOVE_TO(586, -226, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 10),
    MOVE_TO(586, -279, 10),
    FACE(135, 0, 180),
    FACE(315, 0, 10),
    MOVE_TO(620, -328, 10),
    FACE(135, 0, 180),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route2[] = {
    MOVE_TO(282, -357, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(135, 0, 180),
    FACE(270, 0, 10),
    MOVE_TO(354, -357, 10),
    FACE(135, 0, 180),
    FACE(225, 0, 10),
    MOVE_TO(399, -310, 10),
    FACE(270, 0, 120),
    FACE(180, 0, 180),
    FACE(45, 0, 10),
    MOVE_TO(354, -357, 10),
    FACE(225, 0, 180),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route3[] = {
    MOVE_TO(380, -92, 10),
    FACE(180, 0, 10),
    TIMED_ACTION(2, 60),
    MOVE_TO(380, -45, 10),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 120),
    MOVE_TO(326, -45, 10),
    FACE(90, 0, 60),
    FACE(270, 0, 10),
    MOVE_TO(380, -45, 10),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 120),
    MOVE_TO(326, -45, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 10),
    MOVE_TO(380, -45, 10),
    FACE(0, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route4[] = {
    MOVE_TO(276, -45, 10),
    FACE(270, 0, 10),
    TIMED_ACTION(2, 10),
    FACE(90, 0, 10),
    MOVE_TO(220, -45, 10),
    FACE(0, 0, 180),
    FACE(270, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route5[] = {
    MOVE_TO(307, -175, 10),
    FACE(315, 0, 10),
    TIMED_ACTION(2, 10),
    FACE(90, 0, 10),
    MOVE_TO(265, -175, 10),
    FACE(90, 0, 60),
    FACE(315, 0, 10),
    TIMED_ACTION(2, 10),
    FACE(270, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route6[] = {
    MOVE_TO(95, -322, 10),
    FACE(135, 0, 120),
    FACE(225, 0, 10),
    TIMED_ACTION(2, 10),
    FACE(315, 0, 10),
    MOVE_TO(122, -363, 10),
    FACE(135, 0, 180),
    FACE(225, 0, 10),
    MOVE_TO(152, -345, 10),
    FACE(135, 0, 120),
    FACE(225, 0, 10),
    MOVE_TO(182, -284, 10),
    FACE(270, 0, 180),
    FACE(315, 0, 180),
    FACE(135, 0, 10),
    TIMED_ACTION(2, 10),
    FACE(45, 0, 10),
    MOVE_TO(152, -345, 10),
    FACE(180, 0, 120),
    FACE(45, 0, 10),
    MOVE_TO(122, -363, 10),
    FACE(270, 0, 180),
    FACE(135, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route7[] = {
    MOVE_TO(53, -420, 10),
    FACE(180, 0, 10),
    TIMED_ACTION(2, 10),
    MOVE_TO(79, -360, 10),
    FACE(180, 0, 180),
    FACE(225, 0, 10),
    TIMED_ACTION(2, 10),
    FACE(0, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage22Route8[] = {
    MOVE_TO(82, -248, 10),
    FACE(315, 0, 120),
    FACE(0, 0, 120),
    FACE(225, 0, 10),
    MOVE_TO(86, -177, 10),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 10),
    FACE(270, 0, 180),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 10),
    FACE(0, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage22Scripts[][2] = {
    {stage22Route0, 0},
    {stage22Route1, 0},
    {stage22Route2, 0},
    {stage22Route3, 0},
    {stage22Route4, 0},
    {stage22Route5, 0},
    {stage22Route6, 0},
    {stage22Route7, 0},
    {stage22Route8, 0},
};

DATA_SECTION EnemyPlacement stage22Enemies[] = {
    {53, 30, 0, 0, 90, 0x7, 0, {4490, -252, -2260, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[0]},
    {55, 32, 0, 0, 180, 0x7, 0, {5860, -84, -2790, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[1]},
    {53, 30, 0, 0, 90, 0x7, 0, {2820, -311, -3570, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[2]},
    {53, 30, 0, 0, 180, 0x7, 0, {3800, -32, -920, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[3]},
    {55, 32, 0, 0, 90, 0x7, 0, {2760, -32, -460, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[4]},
    {55, 32, 0, 0, 270, 0x7, 0, {3070, -734, -1750, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[5]},
    {55, 32, 0, 0, 135, 0x7, 0, {950, -167, -3220, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[6]},
    {55, 32, 0, 0, 180, 0x7, 0, {530, -111, -4200, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[7]},
    {53, 30, 0, 0, 315, 0x7, 0, {820, -198, -3480, 1}, 7, {}, 0, 0, 0, 0, stage22Scripts[8]},
};

DATA_SECTION EnemyCommand stage23Route0[] = {
    PASS_THROUGH(437, -278, 10),
    FACE(180, 0, 120),
    FACE(0, 0, 10),
    MOVE_TO(430, -464, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    MOVE_TO(430, -409, 10),
    FACE(90, 0, 10),
    MOVE_TO(301, -409, 10),
    MOVE_TO(267, -433, 10),
    FACE(0, 0, 10),
    MOVE_TO(267, -522, 10),
    FACE(180, 0, 10),
    {18, 1, 0},  // Continue on the second script.
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage23Route1[] = {
    MOVE_TO(267, -412, 10),
    FACE(270, 0, 10),
    MOVE_TO(360, -412, 10),
    FACE(90, 0, 180),
    FACE(270, 0, 10),
    MOVE_TO(438, -412, 10),
    FACE(180, 0, 10),
    MOVE_TO(438, -200, 10),
    MOVE_TO(438, -15, 10),
    FACE(90, 0, 10),
    MOVE_TO(370, -15, 10),
    FACE(0, 0, 10),
    MOVE_TO(370, -50, 10),
    FACE(90, 0, 180),
    FACE(0, 0, 180),
    REPEAT_FROM(12),
};

DATA_SECTION EnemyCommand stage23Route2[] = {
    PASS_THROUGH(369, -545, 10),
    FACE(90, 0, 10),
    MOVE_TO(315, -545, 10),
    FACE(180, 0, 10),
    MOVE_TO(315, -490, 10),
    FACE(0, 0, 10),
    MOVE_TO(315, -545, 10),
    FACE(270, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage23Route3[] = {
    PASS_THROUGH(229, -525, 10),
    FACE(90, 0, 10),
    MOVE_TO(144, -525, 10),
    FACE(270, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage23Route4[] = {
    PASS_THROUGH(95, -371, 10),
    FACE(0, 0, 60),
    FACE(180, 0, 60),
    FACE(270, 0, 10),
    MOVE_TO(229, -371, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage23Route5[] = {
    PASS_THROUGH(22, -373, 10),
    FACE(270, 0, 10),
    MOVE_TO(55, -373, 10),
    FACE(90, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage23Route6[] = {
    PASS_THROUGH(36, -48, 10),
    FACE(0, 0, 10),
    MOVE_TO(36, -145, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 10),
    TIMED_ACTION(12, 60),
    MOVE_TO(36, -220, 10),
    FACE(270, 0, 10),
    MOVE_TO(78, -220, 10),
    FACE(315, 0, 180),
    FACE(225, 0, 180),
    FACE(90, 0, 10),
    MOVE_TO(36, -220, 10),
    FACE(180, 0, 10),
    MOVE_TO(36, -200, 10),
    FACE(180, 0, 10),
    TIMED_ACTION(12, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage23Route7[] = {
    PASS_THROUGH(226, -26, 10),
    FACE(90, 0, 10),
    MOVE_TO(178, -26, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 10),
    MOVE_TO(93, -26, 10),
    FACE(270, 0, 10),
    MOVE_TO(130, -26, 10),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage23Route8[] = {
    PASS_THROUGH(350, -255, 10),
    FACE(180, 0, 10),
    MOVE_TO(350, -200, 10),
    FACE(90, 0, 10),
    MOVE_TO(289, -200, 10),
    FACE(270, 0, 10),
    MOVE_TO(350, -200, 10),
    FACE(0, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage23Scripts[][2] = {
    {stage23Route0, stage23Route1},
    {stage23Route2, 0},
    {stage23Route3, 0},
    {stage23Route4, 0},
    {stage23Route5, 0},
    {stage23Route6, 0},
    {stage23Route7, 0},
    {stage23Route8, 0},
};

DATA_SECTION EnemyPlacement stage23Enemies[] = {
    {52, 29, 0, 0, 0, 0x7, 0, {4370, -300, -1580, 1}, 7, {}, 0, 0, 0, 0, stage23Scripts[0]},
    {53, 30, 0, 0, 0, 0x7, 0, {3690, -604, -5450, 1}, 7, {}, 0, 0, 0, 0, stage23Scripts[1]},
    {52, 29, 0, 0, 0, 0x7, 0, {2290, -300, -5250, 1}, 7, {}, 0, 0, 0, 0, stage23Scripts[2]},
    {52, 29, 0, 0, 0, 0x7, 0, {950, -300, -3710, 1}, 7, {10051, 0, 0, 0}, 0, 0, 0, 0, stage23Scripts[3]},
    {53, 30, 0, 0, 0, 0x7, 0, {220, -300, -3730, 1}, 7, {}, 0, 0, 0, 0, stage23Scripts[4]},
    {52, 29, 0, 0, 0, 0x7, 0, {360, -300, -480, 1}, 7, {}, 0, 0, 0, 0, stage23Scripts[5]},
    {53, 30, 0, 0, 90, 0x7, 0, {2260, -300, -260, 1}, 7, {}, 0, 0, 0, 0, stage23Scripts[6]},
    {53, 30, 0, 0, 180, 0x7, 0, {3500, -300, -2550, 1}, 7, {}, 0, 0, 0, 0, stage23Scripts[7]},
};

DATA_SECTION EnemyCommand stage24Route0[] = {
    MOVE_TO(623, -267, 10),
    FACE(90, 0, 10),
    MOVE_TO(470, -267, 60),
    FACE(180, 0, 10),
    MOVE_TO(470, -173, 10),
    FACE(270, 0, 60),
    PASS_THROUGH(616, -173, 10),
    TIMED_ACTION(23, 90),
    FACE(90, 1, 60),
    MOVE_TO(470, -173, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 60),
    MOVE_TO(470, -267, 60),
    FACE(270, 0, 10),
    MOVE_TO(623, -267, 10),
    FACE(0, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route1[] = {
    PASS_THROUGH(480, -337, 10),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 10),
    MOVE_TO(480, -389, 10),
    FACE(0, 0, 10),
    MOVE_TO(480, -474, 10),
    FACE(90, 0, 60),
    PASS_THROUGH(416, -474, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 10),
    MOVE_TO(480, -474, 10),
    FACE(180, 0, 10),
    MOVE_TO(480, -389, 10),
    FACE(180, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route2[] = {
    MOVE_TO(323, -99, 10),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 120),
    FACE(45, 0, 60),
    TIMED_ACTION(2, 120),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route3[] = {
    MOVE_TO(358, -212, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 1, 10),
    MOVE_TO(275, -212, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 2, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route4[] = {
    PASS_THROUGH(127, -190, 10),
    FACE(0, 0, 10),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 10),
    MOVE_TO(127, -124, 10),
    FACE(0, 0, 120),
    FACE(270, 0, 10),
    MOVE_TO(172, -124, 10),
    FACE(90, 0, 10),
    PASS_THROUGH(127, -124, 10),
    FACE(0, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route5[] = {
    MOVE_TO(155, -325, 10),
    FACE(180, 0, 10),
    MOVE_TO(155, -276, 10),
    FACE(180, 0, 120),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 10),
    PASS_THROUGH(155, -325, 10),
    FACE(270, 0, 120),
    FACE(180, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route6[] = {
    MOVE_TO(330, -378, 10),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 300),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route7[] = {
    MOVE_TO(315, -473, 10),
    FACE(270, 0, 180),
    TIMED_ACTION(2, 90),
    FACE(180, 0, 120),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route8[] = {
    MOVE_TO(280, -618, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 10),
    MOVE_TO(265, -618, 10),
    FACE(315, 0, 180),
    FACE(180, 0, 10),
    MOVE_TO(225, -618, 10),
    FACE(180, 0, 180),
    FACE(270, 0, 10),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage24Route9[] = {
    MOVE_TO(319, -535, 10),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(45, 0, 180),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage24Scripts[][2] = {
    {stage24Route0, 0},
    {stage24Route1, 0},
    {stage24Route2, 0},
    {stage24Route3, 0},
    {stage24Route4, 0},
    {stage24Route5, 0},
    {stage24Route6, 0},
    {stage24Route7, 0},
    {stage24Route8, 0},
    {stage24Route9, 0},
};

DATA_SECTION EnemyPlacement stage24Enemies[] = {
    {3, 1, 0, 0, 180, 0x297, 1000, {6230, -502, -5120, 1}, 7, {}, 0, 0, 0, 0, 0},
    {46, 23, 0, 0, 90, 0x7, 0, {6230, -502, -2670, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[0]},
    {47, 24, 0, 0, 180, 0x7, 0, {4800, -502, -3370, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[1]},
    {48, 25, 0, 0, 0, 0x7, 0, {3230, -804, -990, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[2]},
    {46, 23, 0, 0, 270, 0x7, 0, {2750, -802, -2120, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[3]},
    {47, 24, 0, 0, 0, 0x7, 0, {1270, -502, -1900, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[4]},
    {46, 23, 0, 0, 180, 0x7, 0, {1550, -502, -3250, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[5]},
    {48, 25, 0, 0, 135, 0x7, 0, {3300, -804, -3780, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[6]},
    {47, 24, 0, 0, 270, 0x5, 0, {3150, -808, -4730, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[7]},
    {47, 24, 0, 0, 180, 0x5, 0, {2800, -804, -6180, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[8]},
    {47, 24, 0, 0, 135, 0x7, 0, {3190, -502, -5350, 1}, 7, {}, 0, 0, 0, 0, stage24Scripts[9]},
};

DATA_SECTION EnemyCommand stage25Route0[] = {
    PASS_THROUGH(408, -175, 60),
    FACE(90, 0, 120),
    TIMED_ACTION(6, 60),
    MOVE_TO(289, -175, 60),
    FACE(0, 0, 120),
    TIMED_ACTION(2, 60),
    FACE(270, 1, 120),
    MOVE_TO(408, -175, 60),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route1[] = {
    MOVE_TO(403, -233, 60),
    FACE(0, 0, 60),
    TIMED_ACTION(2, 120),
    FACE(90, 2, 60),
    MOVE_TO(354, -233, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 1, 120),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route2[] = {
    MOVE_TO(445, -299, 10),
    FACE(135, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 0, 120),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route3[] = {
    MOVE_TO(402, -375, 10),
    FACE(225, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 1, 180),
    FACE(225, 2, 180),
    FACE(90, 1, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route4[] = {
    MOVE_TO(219, -365, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(90, 2, 10),
    MOVE_TO(130, -365, 10),
    FACE(180, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(270, 2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route5[] = {
    MOVE_TO(32, -347, 10),
    FACE(270, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 180),
    FACE(0, 0, 60),
    TIMED_ACTION(6, 60),
    TIMED_ACTION(14, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route6[] = {
    MOVE_TO(21, -175, 10),
    FACE(315, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 180),
    FACE(315, 0, 180),
    FACE(180, 0, 120),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route7[] = {
    MOVE_TO(140, -108, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    FACE(0, 1, 10),
    MOVE_TO(140, -130, 10),
    FACE(135, 0, 180),
    FACE(0, 1, 10),
    TIMED_ACTION(6, 60),
    MOVE_TO(140, -164, 60),
    FACE(270, 0, 10),
    MOVE_TO(175, -164, 60),
    FACE(180, 0, 10),
    MOVE_TO(175, -108, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route8[] = {
    MOVE_TO(256, -94, 10),
    FACE(270, 0, 120),
    TIMED_ACTION(2, 60),
    FACE(315, 2, 180),
    FACE(270, 1, 60),
    TIMED_ACTION(2, 120),
    FACE(315, 2, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route9[] = {
    MOVE_TO(253, -136, 10),
    FACE(270, 0, 120),
    FACE(0, 2, 10),
    MOVE_TO(253, -175, 10),
    FACE(90, 0, 60),
    TIMED_ACTION(2, 120),
    FACE(180, 2, 120),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route10[] = {
    MOVE_TO(189, -73, 10),
    FACE(90, 0, 60),
    FACE(45, 0, 60),
    FACE(0, 0, 60),
    FACE(45, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage25Route11[] = {
    MOVE_TO(198, -258, 10),
    FACE(135, 0, 120),
    TIMED_ACTION(2, 60),
    FACE(180, 2, 180),
    FACE(135, 1, 60),
    TIMED_ACTION(2, 120),
    FACE(180, 2, 60),
    TIMED_ACTION(2, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage25Scripts[][2] = {
    {stage25Route0, 0},
    {stage25Route1, 0},
    {stage25Route2, 0},
    {stage25Route3, 0},
    {stage25Route4, 0},
    {stage25Route5, 0},
    {stage25Route6, 0},
    {stage25Route7, 0},
    {stage25Route8, 0},
    {stage25Route9, 0},
    {stage25Route10, 0},
    {stage25Route11, 0},
};

DATA_SECTION EnemyPlacement stage25Enemies[] = {
    {49, 26, 0, 0, 90, 0x4, 0, {4080, -100, -1750, 1}, 7, {10012, 10012, 0, 0}, 0, 0, 0, 0, stage25Scripts[0]},
    {51, 28, 0, 0, 90, 0x4, 0, {4030, -100, -2330, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[1]},
    {49, 26, 0, 0, 135, 0x4, 0, {4450, -100, -2990, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[2]},
    {50, 27, 0, 0, 135, 0x4, 0, {4020, -100, -3750, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[3]},
    {51, 28, 0, 0, 90, 0x4, 0, {2190, -100, -3650, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[4]},
    {49, 26, 0, 0, 135, 0x4, 0, {320, -100, -3470, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[5]},
    {49, 26, 0, 0, 135, 0x4, 0, {310, -100, -1750, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[6]},
    {50, 27, 0, 0, 135, 0x4, 0, {1400, -10, -1080, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[7]},
    {51, 28, 0, 0, 270, 0x4, 0, {2560, -702, -940, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[8]},
    {51, 28, 0, 0, 270, 0x4, 0, {2530, -702, -1360, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[9]},
    {50, 27, 0, 0, 135, 0x4, 0, {1890, -701, -730, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[10]},
    {51, 28, 0, 0, 270, 0x4, 0, {1980, -702, -2580, 1}, 7, {}, 0, 0, 0, 0, stage25Scripts[11]},
};

DATA_SECTION EnemyPlacement stage26Enemies[] = {
    {22, 26, 0, 0, 90, 0x4, 0, {0, 0, 0, 1}, 7, {}, 2, 1, 0, 0, 0},
    {22, 28, 0, 0, 90, 0x4, 0, {0, 0, 0, 1}, 7, {}, 3, 1, 0, 0, 0},
    {22, 26, 0, 0, 135, 0x4, 0, {0, 0, 0, 1}, 7, {}, 4, 1, 0, 0, 0},
    {22, 27, 0, 0, 135, 0x4, 0, {0, 0, 0, 1}, 7, {}, 5, 1, 0, 0, 0},
};

// Both remaining layouts of stage 26 use this second set.
DATA_SECTION EnemyPlacement stage26AlternateEnemies[] = {
    {22, 26, 0, 0, 90, 0x4, 0, {0, 0, 0, 1}, 7, {}, 2, 1, 0, 0, 0},
    {22, 28, 0, 0, 90, 0x4, 0, {0, 0, 0, 1}, 7, {}, 3, 1, 0, 0, 0},
    {22, 26, 0, 0, 135, 0x4, 0, {0, 0, 0, 1}, 7, {}, 4, 1, 0, 0, 0},
    {22, 27, 0, 0, 135, 0x4, 0, {0, 0, 0, 1}, 7, {}, 5, 1, 0, 0, 0},
};

DATA_SECTION EnemyCommand stage28Route0[] = {
    MOVE_TO(1166, -536, 60),
    FACE(270, 0, 60),
    MOVE_TO(1200, -536, 60),
    FACE(225, 0, 10),
    TIMED_ACTION(2, 60),
    FACE(0, 0, 60),
    TIMED_ACTION(6, 60),
    MOVE_TO(1200, -610, 60),
    FACE(90, 0, 60),
    MOVE_TO(1166, -610, 60),
    FACE(45, 0, 10),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage28Route1[] = {
    MOVE_TO(1295, -685, 10),
    FACE(0, 0, 10),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 60),
    MOVE_TO(1295, -606, 60),
    FACE(270, 0, 10),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 60),
    MOVE_TO(1295, -533, 60),
    FACE(270, 0, 60),
    MOVE_TO(1389, -533, 60),
    FACE(0, 0, 60),
    TIMED_ACTION(6, 60),
    MOVE_TO(1389, -610, 60),
    FACE(90, 0, 60),
    MOVE_TO(1295, -610, 60),
    FACE(180, 0, 120),
    FACE(0, 1, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage28Route2[] = {
    MOVE_TO(1339, -406, 60),
    FACE(180, 0, 60),
    MOVE_TO(1339, -336, 60),
    FACE(90, 0, 60),
    MOVE_TO(1289, -336, 60),
    FACE(0, 0, 60),
    MOVE_TO(1289, -374, 60),
    FACE(270, 0, 60),
    MOVE_TO(1339, -374, 60),
    FACE(45, 0, 10),
    TIMED_ACTION(2, 60),
    FACE(270, 0, 60),
    MOVE_TO(1386, -374, 60),
    FACE(0, 0, 60),
    MOVE_TO(1386, -406, 60),
    FACE(90, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand stage28Route3[] = {
    MOVE_TO(1066, -458, 60),
    FACE(315, 0, 10),
    TIMED_ACTION(2, 60),
    FACE(180, 0, 60),
    MOVE_TO(1066, -402, 60),
    FACE(90, 0, 60),
    MOVE_TO(1000, -402, 60),
    FACE(0, 0, 60),
    MOVE_TO(1000, -458, 60),
    FACE(270, 0, 60),
    REPEAT_FROM(0),
};

DATA_SECTION EnemyCommand *stage28Scripts[][2] = {
    {stage28Route0, 0},
    {stage28Route1, 0},
    {stage28Route2, 0},
    {stage28Route3, 0},
};

DATA_SECTION EnemyPlacement stage28Enemies[] = {
    {44, 16, 0, 0, 0, 0x287, 0, {0, 0, 0, 1}, 7, {}, 3, 1, 320, -50, 0},
    {46, 23, 0, 0, 270, 0x283, 1500, {0, 0, 0, 1}, 7, {}, 2, 1, 158, -1111, stage28Scripts[0]},
    {46, 23, 0, 0, 0, 0x283, 1500, {0, 0, 0, 1}, 7, {}, 2, 1, 158, -1111, stage28Scripts[1]},
    {48, 25, 0, 0, 180, 0x283, 1500, {0, 0, 0, 1}, 7, {}, 2, 1, 158, -1111, stage28Scripts[2]},
    {47, 24, 0, 0, 315, 0x283, 1500, {0, 0, 0, 1}, 7, {}, 2, 1, 158, -1111, stage28Scripts[3]},
};

EnemyPlacement *stageEnemyPlacements()
{
    EnemyPlacement *placements = 0;
    switch (currentStage) {
    default:
        break;
    case 0: case 1: case 2: case 3: case 4:
    case 5: case 6: case 7: case 8: case 9:
    case 29: case 30:
        placements = enemyBank.placements;
        break;
    case 12: placements = stage12Enemies; break;
    case 13: placements = stage13Enemies; break;
    case 14: placements = stage14Enemies; break;
    case 15: placements = stage15Enemies; break;
    case 20: placements = stage20Enemies; break;
    case 21: placements = stage21Enemies; break;
    case 22: placements = stage22Enemies; break;
    case 23: placements = stage23Enemies; break;
    case 24: placements = stage24Enemies; break;
    case 25: placements = stage25Enemies; break;
    case 17: placements = stage17Enemies; break;
    case 26:
        if (!stageLayout)
            placements = stage26Enemies;
        else
            placements = stage26AlternateEnemies;
        break;
    case 16: placements = stage16Enemies; break;
    case 28: placements = stage28Enemies;
    }
    return placements;
}
