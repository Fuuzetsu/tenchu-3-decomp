#pragma once

// The results screen displays these components separately. missionScore
// sums them in a different order, also used for the in-game score display.
enum MissionPoints {
    RegularKillPoints = 5,
    StealthKillPoints = 20,
    InnocentKillPenalty = -50,
    ScoreCodeBonus = 100,
    ContinuePenalty = -200
};

// The first sighting incurs both the flat and per-sighting deductions.
// Keep the repeated evaluation emitted by VC7.1 in both scoring paths.
#define SIGHTING_SCORE(count) (450 - ((count) * 30 + ((count) ? 150 : 0)))
#define STEALTH_BONUS(count) (SIGHTING_SCORE(count) < 0 ? 0 : SIGHTING_SCORE(count))
