#include "item_actions.h"
#include "linkage.h"

// The callbacks handle holding, release, obstacle contact and ground contact in order.
DATA_SECTION TaskCallback defaultItemActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback ironSpikeActions[] = {
    holdWorldItem, throwIronSpike, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback hookActions[] = {
    holdWorldItem, launchHook, stopHook, stopHook
};
DATA_SECTION TaskCallback healingPotionActions[] = {
    holdWorldItem, tossPotion, bounceWorldItem, landPotion
};
DATA_SECTION TaskCallback antidoteActions[] = {
    holdWorldItem, tossPotion, bounceWorldItem, landPotion
};
DATA_SECTION TaskCallback shurikenActions[] = {
    holdWorldItem, throwShuriken, deflectShuriken, landShuriken
};
DATA_SECTION TaskCallback needleActions[] = {
    holdWorldItem, throwNeedle, deflectNeedle, landNeedle
};
DATA_SECTION TaskCallback blowpipeActions[] = {
    holdWorldItem, fireBlowpipe, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback caltropActions[] = {
    holdWorldItem, scatterCaltrop, bounceCaltrop, landCaltrop
};
DATA_SECTION TaskCallback grenadeActions[] = {
    holdWorldItem, throwGrenade, bounceGrenade, landGrenade
};
DATA_SECTION TaskCallback mineActions[] = {
    placeExplosive, throwWorldItem, bounceWorldItem, armMine
};
DATA_SECTION TaskCallback smokeBombActions[] = {
    holdWorldItem, throwSmokeBomb, bounceSmokeBomb, landSmokeBomb
};
DATA_SECTION TaskCallback poisonedRiceActions[] = {
    holdWorldItem, throwBait, bounceBait, landBait
};
DATA_SECTION TaskCallback coloredRiceActions[] = {
    placeColoredRice, throwWorldItem, bounceWorldItem, landColoredRice
};
DATA_SECTION TaskCallback strengthPotionActions[] = {
    holdWorldItem, tossPotion, bounceWorldItem, landPotion
};
DATA_SECTION TaskCallback keyActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, landKey
};
DATA_SECTION TaskCallback fireArrowActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback disguiseActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback alternateDisguiseActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback revivalActions[] = {
    useRevivalItem, useRevivalItem, bounceRevivalItem, landRevivalItem
};
DATA_SECTION TaskCallback spreadShotActions[] = {
    holdWorldItem, throwSpreadShot, hitSpreadShot, hitSpreadShot
};
DATA_SECTION TaskCallback spreadNeedleActions[] = {
    holdWorldItem, throwSpreadShot, hitSpreadShot, hitSpreadShot
};
DATA_SECTION TaskCallback dogWhistleActions[] = {
    holdWorldItem, tossDogWhistle, bounceWorldItem, landDogWhistle
};
DATA_SECTION TaskCallback magazineActions[] = {
    holdWorldItem, tossMagazine, bounceMagazine, landMagazine
};
DATA_SECTION TaskCallback bambooGunActions[] = {
    holdWorldItem, fireBambooGun, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback pinwheelActions[] = {
    holdWorldItem, launchPinwheel, bouncePinwheel, landPinwheel
};
DATA_SECTION TaskCallback trapActions[] = {
    placeTrap, throwWorldItem, bounceWorldItem, openTrap
};
DATA_SECTION TaskCallback fireworksActions[] = {
    placeExplosive, throwWorldItem, bounceWorldItem, launchFireworks
};
DATA_SECTION TaskCallback charmActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback slot44Actions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback slot45Actions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback eggActions[] = {
    holdWorldItem, throwWorldItem, breakEgg, breakEgg
};
DATA_SECTION TaskCallback riceBallActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback scrollActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback coinActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback coinBoxActions[] = {
    holdWorldItem, throwWorldItem, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback powderBoxActions[] = {
    placePowderBox, throwWorldItem, bounceWorldItem, armPowderBox
};
DATA_SECTION TaskCallback longevityPotionActions[] = {
    holdWorldItem, tossPotion, bounceWorldItem, landPotion
};
DATA_SECTION TaskCallback flashBombActions[] = {
    holdWorldItem, throwFlashBomb, bounceSmokeBomb, landFlashBomb
};
DATA_SECTION TaskCallback alternateGunActions[] = {
    holdWorldItem, fireBambooGun, bounceWorldItem, settleWorldItem
};
DATA_SECTION TaskCallback dartActions[] = {
    holdWorldItem, fireBlowpipe, hitDart, hitDart
};
DATA_SECTION TaskCallback heldOnlyActions[] = {
    holdWorldItem, holdWorldItem
};

DATA_SECTION ItemDefinition itemDefinitions[60] = {
    // 0
    {0x07000, defaultItemActions},
    {0x07000, ironSpikeActions},
    {0x07000, hookActions},
    {0x00000, healingPotionActions},
    {0x188e0, antidoteActions},
    {0x0df20, shurikenActions},
    {0x0cce0, needleActions},
    {0x1cc30, blowpipeActions},
    {0x0c680, caltropActions},
    {0x08bb0, grenadeActions},
    // 10
    {0x05470, mineActions},
    {0x0adb0, smokeBombActions},
    {0x0f360, poisonedRiceActions},
    {0x1d100, coloredRiceActions},
    {0x13730, strengthPotionActions},
    {0x1fcb0, defaultItemActions},
    {0x1f510, defaultItemActions},
    {0x1fcb0, scrollActions},
    {0x1f510, fireArrowActions},
    {0x1fcb0, defaultItemActions},
    // 20
    {0x1fcb0, disguiseActions},
    {0x11140, defaultItemActions},
    {0x1fcb0, revivalActions},
    {0x04be0, spreadShotActions},
    {0x0d010, dogWhistleActions},
    {0x2b4a0, magazineActions},
    {0x2a3d0, bambooGunActions},
    {0x0cce0, spreadNeedleActions},
    {0x1f510, heldOnlyActions},
    {0x2c8a0, alternateDisguiseActions},
    // 30
    {0x1d970, pinwheelActions},
    {0x1f510, heldOnlyActions},
    {0x1f510, defaultItemActions},
    {0x1f510, defaultItemActions},
    {0x1f510, defaultItemActions},
    {0x1f510, defaultItemActions},
    {0x1f510, defaultItemActions},
    {0x1f510, defaultItemActions},
    {0x1f510, defaultItemActions},
    {0x1f510, defaultItemActions},
    // 40
    {0x1f510, defaultItemActions},
    {0x20fe0, trapActions},
    {0x23bd0, fireworksActions},
    {0x24470, charmActions},
    {0x1f510, slot44Actions},
    {0x1f510, slot45Actions},
    {0x24670, eggActions},
    {0x1f510, defaultItemActions},
    {0x207f0, riceBallActions},
    {0x1e130, keyActions},
    // 50
    {0x2bfa0, powderBoxActions},
    {0x1fcb0, defaultItemActions},
    {0x2f7a0, keyActions},
    {0x1f510, defaultItemActions},
    {0x1ca60, alternateGunActions},
    {0x1ca60, dartActions},
    {0x2d860, coinActions},
    {0x2d160, coinBoxActions},
    {0x00000, longevityPotionActions},
    {0x0adb0, flashBombActions},
};
