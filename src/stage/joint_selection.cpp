#include "actor_events.h"
#include "character.h"
#include "linkage.h"
#include "scene_actor.h"

DATA_SECTION JointScene *jointScene = 0;

// Pairs are named with the lead first. The sign is relative to the
// direction behind the victim. The positive branch includes zero.
DATA_SECTION ActorFrameEvent rikimaruAyamePositive[] = {
    {3, FrameSound, 24, 0},
    {5, FrameBlendEyes, 7, 10},
    {5, FrameBlendMouth, 1, 10},
    {5, FrameVoice, 8, 0},
    {35, FrameSound, 67, 0},
    {47, FrameSound, 3198, 0},
    {47, FrameVoice, 8, 0},
    {103, FrameSound, 57, 0},
    {106, FrameSound, 5, 0},
    {110, FrameVoice, 9, 0},
    {110, FrameEffect, 9, 9},
    {163, FrameSound, 29, 0},
    {186, FrameSound, 24, 0},
    {211, FrameSound, 3008, 0},
    {220, FrameSound, 6, 0},
    {283, FrameSound, 3007, 0},
    {308, FrameSound, 65, 0},
    {308, FrameSound, 63, 0},
    {312, FrameSound, 4, 0},
    {312, FrameSound, 5, 0},
    {320, FrameSound, 67, 0},
    {360, FrameEffect, 8, 1},
    {370, FrameVoice, 14, 0},
    {382, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruAyameNegative[] = {
    {4, FrameSound, 3007, 0},
    {12, FrameSound, 24, 0},
    {22, FrameSound, 33, 0},
    {33, FrameSound, 32, 0},
    {33, FrameVoice, 9, 0},
    {33, FrameBlendEyes, 7, 10},
    {33, FrameBlendMouth, 1, 10},
    {90, FrameSound, 3007, 0},
    {131, FrameSound, 24, 0},
    {132, FrameSound, 57, 0},
    {138, FrameSound, 3, 0},
    {138, FrameVoice, 8, 0},
    {179, FrameSound, 31, 0},
    {179, FrameVoice, 9, 0},
    {187, FrameSound, 8, 0},
    {209, FrameSound, 67, 0},
    {258, FrameSound, 24, 0},
    {295, FrameSound, 49, 0},
    {295, FrameSound, 3007, 0},
    {296, FrameVoice, 9, 0},
    {339, FrameSound, 3, 0},
    {371, FrameSound, 3, 0},
    {411, FrameSound, 4, 0},
    {416, FrameEffect, 8, 1},
    {477, FrameSound, 58, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameRikimaruPositive[] = {
    {9, FrameSound, 67, 0},
    {12, FrameBlendEyes, 7, 10},
    {12, FrameBlendMouth, 1, 10},
    {12, FrameVoice, 8, 0},
    {22, FrameSound, 33, 0},
    {52, FrameSound, 29, 0},
    {104, FrameSound, 58, 0},
    {147, FrameSound, 57, 0},
    {151, FrameSound, 3, 0},
    {153, FrameVoice, 8, 0},
    {153, FrameBreakApart, 80, 0},
    {200, FrameEffect, 8, 1},
    {296, FrameSound, 59, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameRikimaruNegative[] = {
    {17, FrameSound, 59, 0},
    {22, FrameSound, 4, 0},
    {22, FrameBlendEyes, 7, 10},
    {22, FrameBlendMouth, 1, 10},
    {37, FrameSound, 57, 0},
    {41, FrameSound, 5, 0},
    {41, FrameVoice, 8, 0},
    {57, FrameSound, 33, 0},
    {73, FrameSound, 49, 0},
    {73, FrameVoice, 9, 0},
    {79, FrameSound, 29, 0},
    {152, FrameSound, 5, 0},
    {152, FrameVoice, 9, 0},
    {168, FrameEffect, 8, 1},
    {174, FrameSound, 30, 0},
    {192, FrameSound, 8, 0},
    {222, FrameSound, 59, 0},
    {240, FrameSound, 57, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameTesshuPositive[] = {
    {7, FrameSound, 6, 0},
    {36, FrameSound, 67, 0},
    {36, FrameBlendEyes, 7, 10},
    {36, FrameBlendMouth, 1, 10},
    {36, FrameVoice, 8, 0},
    {60, FrameSound, 48, 0},
    {75, FrameVoice, 8, 0},
    {90, FrameSound, 3007, 0},
    {114, FrameSound, 33, 0},
    {235, FrameSound, 6, 0},
    {286, FrameSound, 67, 0},
    {314, FrameSound, 48, 0},
    {321, FrameSound, 32, 0},
    {325, FrameSound, 3198, 0},
    {325, FrameVoice, 9, 0},
    {415, FrameSound, 24, 0},
    {434, FrameSound, 3007, 0},
    {538, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameTesshuNegative[] = {
    {13, FrameSound, 67, 0},
    {39, FrameBlendEyes, 7, 10},
    {39, FrameBlendMouth, 1, 10},
    {39, FrameSound, 3194, 0},
    {39, FrameVoice, 8, 0},
    {53, FrameSound, 6, 0},
    {55, FrameSound, 33, 0},
    {97, FrameSound, 3007, 0},
    {98, FrameSound, 3196, 0},
    {98, FrameVoice, 9, 0},
    {114, FrameSound, 62, 0},
    {118, FrameSound, 31, 0},
    {128, FrameSound, 61, 0},
    {132, FrameSound, 31, 0},
    {153, FrameSound, 33, 0},
    {163, FrameSound, 32, 0},
    {185, FrameSound, 67, 0},
    {225, FrameSound, 24, 0},
    {245, FrameSound, 63, 0},
    {251, FrameSound, 32, 0},
    {251, FrameSound, 3198, 0},
    {268, FrameSound, 6, 0},
    {295, FrameSound, 48, 0},
    {300, FrameSound, 3007, 0},
    {307, FrameSound, 32, 0},
    {307, FrameSound, 3198, 0},
    {340, FrameSound, 8, 0},
    {342, FrameSound, 33, 0},
    {402, FrameSound, 59, 0},
    {405, FrameSound, 70, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuAyamePositive[] = {
    {6, FrameSound, 3009, 0},
    {18, FrameSound, 3009, 0},
    {30, FrameSound, 3009, 0},
    {36, FrameSound, 33, 0},
    {40, FrameSound, 67, 0},
    {40, FrameBlendEyes, 7, 10},
    {40, FrameBlendMouth, 1, 10},
    {51, FrameSound, 3194, 0},
    {51, FrameVoice, 8, 0},
    {79, FrameSound, 67, 0},
    {135, FrameSound, 26, 0},
    {160, FrameSound, 3196, 0},
    {160, FrameVoice, 9, 0},
    {209, FrameSound, 3009, 0},
    {228, FrameSound, 3009, 0},
    {238, FrameSound, 65, 0},
    {243, FrameSound, 33, 0},
    {260, FrameSound, 32, 0},
    {260, FrameSound, 3198, 0},
    {260, FrameVoice, 9, 0},
    {311, FrameSound, 3007, 0},
    {343, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuAyameNegative[] = {
    {15, FrameBlendEyes, 7, 10},
    {15, FrameBlendMouth, 1, 10},
    {15, FrameVoice, 8, 0},
    {27, FrameSound, 16, 0},
    {37, FrameSound, 24, 0},
    {58, FrameSound, 67, 0},
    {60, FrameVoice, 8, 0},
    {121, FrameSound, 24, 0},
    {126, FrameSound, 67, 0},
    {160, FrameVoice, 9, 0},
    {225, FrameSound, 65, 0},
    {263, FrameSound, 3009, 0},
    {268, FrameSound, 3009, 0},
    {273, FrameSound, 3009, 0},
    {278, FrameSound, 3009, 0},
    {283, FrameSound, 3007, 0},
    {288, FrameSound, 6, 0},
    {330, FrameSound, 67, 0},
    {363, FrameSound, 64, 0},
    {407, FrameSound, 33, 0},
    {443, FrameSound, 49, 0},
    {445, FrameVoice, 9, 0},
    {482, FrameSound, 30, 0},
    {488, FrameSound, 6, 0},
    {520, FrameEffect, 8, 1},
    {542, FrameSound, 48, 0},
    {564, FrameSound, 3007, 0},
    {581, FrameSound, 3198, 0},
    {582, FrameVoice, 8, 0},
    {620, FrameVoice, 14, 0},
    {651, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruTesshuPositive[] = {
    {13, FrameBlendEyes, 7, 10},
    {13, FrameBlendMouth, 1, 10},
    {13, FrameVoice, 0, 0},
    {27, FrameSound, 29, 0},
    {50, FrameSound, 57, 0},
    {55, FrameSound, 67, 0},
    {55, FrameSound, 49, 0},
    {55, FrameVoice, 8, 0},
    {165, FrameSound, 3198, 0},
    {165, FrameSound, 3, 0},
    {200, FrameSound, 33, 0},
    {202, FrameSound, 30, 0},
    {253, FrameEffect, 8, 1},
    {260, FrameVoice, 14, 0},
    {297, FrameSound, 3196, 0},
    {301, FrameSound, 59, 0},
    {310, FrameSound, 29, 0},
    {310, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent rikimaruTesshuNegative[] = {
    {27, FrameSound, 59, 0},
    {30, FrameSound, 29, 0},
    {32, FrameVoice, 8, 0},
    {32, FrameBlendEyes, 7, 10},
    {32, FrameBlendMouth, 1, 10},
    {57, FrameSound, 3009, 0},
    {92, FrameSound, 3009, 0},
    {98, FrameSound, 67, 0},
    {109, FrameSound, 3, 0},
    {109, FrameVoice, 8, 0},
    {219, FrameSound, 30, 0},
    {260, FrameSound, 30, 0},
    {303, FrameSound, 5, 0},
    {310, FrameEffect, 8, 1},
    {410, FrameSound, 59, 0},
    {415, FrameSound, 29, 0},
    {470, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuRikimaruPositive[] = {
    {1, FrameSound, 3009, 0},
    {10, FrameSound, 3009, 0},
    {19, FrameSound, 3009, 0},
    {33, FrameSound, 24, 0},
    {38, FrameBlendEyes, 7, 10},
    {38, FrameBlendMouth, 1, 10},
    {38, FrameVoice, 8, 0},
    {55, FrameSound, 67, 0},
    {60, FrameSound, 29, 0},
    {65, FrameSound, 16, 0},
    {71, FrameSound, 49, 0},
    {71, FrameVoice, 9, 0},
    {190, FrameSound, 5, 0},
    {210, FrameEffect, 8, 1},
    {232, FrameSound, 67, 0},
    {282, FrameSound, 33, 0},
    {323, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuRikimaruNegative[] = {
    {16, FrameSound, 67, 0},
    {26, FrameBlendEyes, 7, 10},
    {26, FrameBlendMouth, 1, 10},
    {26, FrameVoice, 8, 0},
    {57, FrameSound, 67, 0},
    {149, FrameSound, 58, 0},
    {155, FrameSound, 31, 0},
    {155, FrameSound, 3198, 0},
    {155, FrameVoice, 9, 0},
    {216, FrameSound, 58, 0},
    {221, FrameSound, 31, 0},
    {221, FrameSound, 3198, 0},
    {221, FrameVoice, 9, 0},
    {419, FrameSound, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

int tryJointKill(Actor *attacker, Actor *victim)
{
    struct {
        float side;
        Vec4 approach, position;
        int firstShot;
        ActorFrameEvent *events;
        int secondShot, action;
        float separation;
        Actor *lead, *partner;
    } s;

    if (currentStage < 20 || currentStage > 25)
        return 0;
    if (playerActors[0] == attacker) {
        s.lead = playerActors[0];
        s.partner = playerActors[1];
        jointLeader = 0;
    } else {
        s.lead = playerActors[1];
        s.partner = playerActors[0];
        jointLeader = 1;
    }
    if (s.partner->health < 1.0f)
        return 0;
    if (s.partner->attachment->id == 17 || s.partner->attachment->id == 21)
        return 0;
    if (victim->category >= 3000 && victim->category < 5100 &&
        s.partner->attachment->id != 4 && s.partner->attachment->id != 6)
        return 0;
    switch (s.partner->action) {
    default:
        return 0;
    case 0:
    case 5:
    case 12:
    case 16:
        if (absoluteValue(s.lead->stagePosition.y - s.partner->stagePosition.y) < 200.0f) {
            s.separation = distanceSquared(&s.lead->stagePosition, &s.partner->stagePosition);
            if (s.separation > 160000.0f)
                return 0;
            if (!actorSightBlocked(s.partner, victim, 0)) {
                copyVector(&s.position, &attacker->stagePosition);
                s.position.y -= 10000.0f;
                subtractPosition(&s.approach, &s.lead->position, &victim->position);
                s.side = relativeAngle(s.approach.x, s.approach.z, victim->rotation.y + 3.1415927f);
                if (s.side < 0.0f)
                    s.side = 0.0f;
                else
                    s.side = 1.0f;

                switch (s.lead->type->character) {
                case Rikimaru:
                    if (s.partner->type->character == Tesshu) {
                        if (s.side != 0.0f) {
                            s.action = 9;
                            s.firstShot = 15;
                            s.secondShot = 14;
                            s.events = rikimaruTesshuPositive;
                        } else {
                            s.action = 97;
                            s.firstShot = 20;
                            s.secondShot = 17;
                            s.events = rikimaruTesshuNegative;
                        }
                    } else {
                        if (s.side != 0.0f) {
                            s.action = 2;
                            s.firstShot = 14;
                            s.secondShot = 14;
                            s.events = rikimaruAyamePositive;
                        } else {
                            s.action = 94;
                            s.firstShot = 17;
                            s.secondShot = 17;
                            s.events = rikimaruAyameNegative;
                        }
                    }
                    break;
                case Ayame:
                    if (s.partner->type->character == Tesshu) {
                        if (s.side != 0.0f) {
                            s.action = 9;
                            s.firstShot = 21;
                            s.secondShot = 21;
                            s.events = ayameTesshuPositive;
                        } else {
                            s.action = 97;
                            s.firstShot = 22;
                            s.secondShot = 22;
                            s.events = ayameTesshuNegative;
                        }
                    } else {
                        if (s.side != 0.0f) {
                            s.action = 2;
                            s.firstShot = 18;
                            s.secondShot = 18;
                            s.events = ayameRikimaruPositive;
                        } else {
                            s.action = 94;
                            s.firstShot = 19;
                            s.secondShot = 19;
                            s.events = ayameRikimaruNegative;
                        }
                    }
                    break;
                case Tesshu:
                    if (s.partner->type->character == Ayame) {
                        if (s.side != 0.0f) {
                            s.action = 9;
                            s.firstShot = 20;
                            s.secondShot = 20;
                            s.events = tesshuAyamePositive;
                        } else {
                            s.action = 97;
                            s.firstShot = 15;
                            s.secondShot = 15;
                            s.events = tesshuAyameNegative;
                        }
                    } else {
                        if (s.side != 0.0f) {
                            s.action = 2;
                            s.firstShot = 18;
                            s.secondShot = 21;
                            s.events = tesshuRikimaruPositive;
                        } else {
                            s.action = 94;
                            s.firstShot = 19;
                            s.secondShot = 22;
                            s.events = tesshuRikimaruNegative;
                        }
                    }
                    break;
                default:
                    return 0;
                }
                jointScene = startJointScene(s.lead, s.partner, victim, &s.position, s.action,
                                             s.firstShot, s.secondShot, s.events);
                return 1;
            }
        }
    }
    return 0;
}

Actor *jointPlayer(int player)
{
    if (jointPlayback) {
        for (int i = 0; i < 3; ++i) {
            if (player == jointScene->actors[i]->playerIndex)
                return jointScene->actors[i];
        }
    }
    return 0;
}

Actor *jointTarget()
{
    if (jointPlayback) {
        for (int i = 0; i < 3; ++i) {
            if (jointScene->actors[i]->playerIndex >= 2)
                return jointScene->actors[i];
        }
    }
    return 0;
}
