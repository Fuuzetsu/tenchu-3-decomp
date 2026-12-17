#include "results.h"
#include "scoring.h"

MissionStats missionStats[2];

int missionScore(int player)
{
    MissionStats *stats = &missionStats[player];
    return STEALTH_BONUS(stats->timesSpotted)
         + stats->innocentsKilled * InnocentKillPenalty
         + stats->regularKills * RegularKillPoints
         + stats->stealthKills * StealthKillPoints
         + stats->scoreCodeUses * ScoreCodeBonus
         + (stats->continuesUsed > 0 ? ContinuePenalty : 0);
}
