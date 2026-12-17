#pragma once

#include "enemy_behavior.h"

// Each decision has a separate distribution for contact, near
// and far. The thresholds are chosen by the combat handler.
struct CombatTactics {
    RangeTactics choice, movement, attack;
};

extern CombatTactics bs00Tactics;
extern CombatTactics bs16Tactics;
extern CombatTactics bs17Tactics;
extern CombatTactics bs01Tactics;
extern CombatTactics bs02Tactics1;
extern CombatTactics bs02Tactics2;
extern CombatTactics bs02Tactics3;
extern CombatTactics bs03Tactics1;
extern CombatTactics bs03Tactics2;
extern CombatTactics bs04Tactics;
extern CombatTactics bs05Tactics;
extern CombatTactics bs05AlternateTactics1;
extern CombatTactics bs05AlternateTactics2;
extern CombatTactics bs06Tactics1;
extern CombatTactics bs06Tactics2;
extern CombatTactics bs18Tactics;
extern CombatTactics bs08Tactics1;
extern CombatTactics bs08Tactics2;
extern CombatTactics bs10Tactics;
extern CombatTactics bs11Tactics;
extern CombatTactics pl20Tactics;
extern CombatTactics pl01Tactics;
extern CombatTactics pl02Tactics;
extern CombatTactics bs13Tactics;
extern CombatTactics bs19Tactics;
extern CombatTactics bs21Tactics;
extern CombatTactics bs22Tactics;
extern CombatTactics em00SentryTactics;
extern CombatTactics em00Type47Tactics;
extern CombatTactics em00Type48Tactics;
extern CombatTactics em00VariantTactics;
extern CombatTactics em00Type49Tactics;
extern CombatTactics em00Type50Tactics;
extern CombatTactics em00Type51Tactics;
extern CombatTactics em02Type52Tactics;
extern CombatTactics em02Type53Tactics;
extern CombatTactics em02Variant52Tactics;
extern CombatTactics em02Variant53Tactics;
extern CombatTactics em03Tactics;
extern CombatTactics em03VariantTactics;
extern CombatTactics em04Type55Tactics;
extern CombatTactics em04Type56Tactics;
extern CombatTactics em04Variant55Tactics;
extern CombatTactics em04Variant56Tactics;
extern CombatTactics em05Type57Tactics;
extern CombatTactics em05Type58Tactics;
extern CombatTactics em06Tactics;
extern CombatTactics em07Tactics;
extern CombatTactics em17Tactics;
extern CombatTactics em08Tactics;
extern CombatTactics em09Tactics;
extern CombatTactics em10Tactics;
extern CombatTactics em11Type65Tactics;
extern CombatTactics em11Type66Tactics;
extern CombatTactics em12Type67Tactics;
extern CombatTactics em12Type68Tactics;
extern CombatTactics em15Tactics;
extern CombatTactics em28Tactics;
extern CombatTactics em28VariantTactics;
extern CombatTactics em18Type73Tactics;
extern CombatTactics em18Type74Tactics;
extern CombatTactics em18Type75Tactics;
extern CombatTactics em22Tactics;
extern CombatTactics em23Tactics;
extern CombatTactics em24Tactics;
extern CombatTactics em25Tactics;
extern CombatTactics em29Tactics;
extern CombatTactics em00Type109Tactics;
extern CombatTactics em00Type110Tactics;
extern CombatTactics em30Tactics;
