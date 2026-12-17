#include "session_transport.h"

// The last two entries carry a 64-bit score and the service's rank field.
enum StatType { IntegerStat = 1, LongStat = 2 };

LobbyAttributes::LobbyAttributes()
{
    reset();
}

void LobbyAttributes::reset()
{
    setWins(0);
    setLosses(0);
    setRank(0);
    setPoints(0);
    setWinStreak(0);
    setLossStreak(0);
    setLongestWinStreak(0);
    setLongestLossStreak(0);
    clearLossRecord(0);
    fields[8].id = 0xffff;
    fields[8].type = IntegerStat;
}

int LobbyAttributes::wins() { return fields[0].value; }
int LobbyAttributes::losses() { return fields[1].value; }
int LobbyAttributes::rank() { return fields[2].value; }
long long LobbyAttributes::points() { return fields[7].points; }
int LobbyAttributes::winStreak() { return fields[3].value; }
int LobbyAttributes::lossStreak() { return fields[5].value; }
int LobbyAttributes::longestWinStreak() { return fields[4].value; }
int LobbyAttributes::longestLossStreak() { return fields[6].value; }
LobbyAttribute *LobbyAttributes::data() { return fields; }

void LobbyAttributes::setWins(int count)
{
    fields[0].id = 0;
    fields[0].type = IntegerStat;
    fields[0].value = count;
}

void LobbyAttributes::setLosses(int count)
{
    fields[1].id = 1;
    fields[1].type = IntegerStat;
    fields[1].value = count;
}

void LobbyAttributes::setRank(int level)
{
    fields[2].id = 2;
    fields[2].type = IntegerStat;
    fields[2].value = level;
}

void LobbyAttributes::setPoints(long long score)
{
    fields[7].id = 0xfffe;
    fields[7].type = LongStat;
    fields[7].points = score;
}

void LobbyAttributes::setWinStreak(int count)
{
    fields[3].id = 3;
    fields[3].type = IntegerStat;
    fields[3].value = count;
}

void LobbyAttributes::setLossStreak(int count)
{
    fields[5].id = 5;
    fields[5].type = IntegerStat;
    fields[5].value = count;
}

void LobbyAttributes::setLongestWinStreak(int count)
{
    fields[4].id = 4;
    fields[4].type = IntegerStat;
    fields[4].value = count;
}

void LobbyAttributes::setLongestLossStreak(int count)
{
    fields[6].id = 6;
    fields[6].type = IntegerStat;
    fields[6].value = count;
}

// Reset writes the longest losing streak twice, leaving field 8's value alone.
void LobbyAttributes::clearLossRecord(int count)
{
    fields[6].value = count;
}

int LobbyAttributes::complete()
{
    for (int i = 0; i < 9; ++i) {
        if (!fields[i].type)
            return 0;
    }
    return 1;
}
