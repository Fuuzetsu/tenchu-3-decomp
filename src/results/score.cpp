#include "results.h"

MissionStats missionStats[2];

// The first sighting incurs both the flat deduction and the per-sighting charge.
#define STEALTH_BONUS(count) (450 - ((count) * 30 + ((count) ? 150 : 0)))

int missionScore(int player)
{
    MissionStats *stats = &missionStats[player];
    return (STEALTH_BONUS(stats->timesSpotted) < 0 ? 0 : STEALTH_BONUS(stats->timesSpotted))
         + stats->innocentsKilled * -50
         + stats->regularKills * 5
         + stats->stealthKills * 20
         + stats->scoreBonuses * 100
         + (stats->penaltyCount > 0 ? -200 : 0);
}
