#include "attack_selection.h"
#include "combo_select.h"
#include "weapon_wave.h"

SELECT_ATTACK(selectBs02Special, bs02Special, alternateCombo)
SELECT_ATTACK(selectBs02Combo, bs02Combo, alternateCombo)
SELECT_ATTACK(selectBs02Attack58, bs02Attack58, alternateDoubleStrike)
SELECT_ATTACK(selectBs05Attack58, weaponWaveAction, alternateDoubleStrike)
SELECT_ATTACK(selectBs05Special, bs05Strike, alternateCombo)
SELECT_ATTACK(selectBs05Attack59, bs05Strike, alternateSingleStrike)
SELECT_ATTACK(selectBs06Attack58, bs06Attack58, alternateDoubleStrike)
SELECT_ATTACK(selectBs06Special, bs06Special, alternateCombo)
SELECT_ATTACK(selectBs06AirAttack, bs06AirAttack, airAttack)
SELECT_ATTACK(selectBs18Attack58, bs18Attack58, alternateDoubleStrike)
SELECT_ATTACK(selectBs18Grab, bs18Grab, standardEnemyGrab)
SELECT_ATTACK(selectBs18Combo, bs18Combo, alternateCombo)
SELECT_ATTACK(selectBs18Attack59, bs18Attack59, alternateSingleStrike)
SELECT_ATTACK(selectBs08Attack59, bs08Attack59, alternateSingleStrike)
SELECT_ATTACK(selectBs08Special, bs08Special, alternateCombo)
SELECT_ATTACK(selectBs10Attack59, bs10Attack59, alternateSingleStrike)
SELECT_ATTACK(selectBs19Attack59, bs19Attack59, alternateSingleStrike)
SELECT_ATTACK(selectBs19Attack58, bs19Attack58, alternateDoubleStrike)
SELECT_ATTACK(selectBs19Combo, bs19Combo, alternateCombo)
SELECT_ATTACK(selectBs21Grab, bs21Grab, standardEnemyGrab)
SELECT_ATTACK(selectBs21Combo, bs21Combo, alternateCombo)
SELECT_ATTACK(selectBs21Attack59, bs21Attack59, alternateSingleStrike)
SELECT_ATTACK(selectBs21Attack58, bs21Attack58, alternateDoubleStrike)
SELECT_ATTACK(selectBs22Grab, bs22Grab, standardEnemyGrab)
SELECT_ATTACK(selectBs22Combo, bs22Combo, alternateCombo)
SELECT_ATTACK(selectBs22Attack59, bs22Attack59, alternateSingleStrike)
SELECT_ATTACK(selectBs22Attack58, bs22Attack58, alternateDoubleStrike)

SELECT_ATTACK(selectEm04Special, em04Special, alternateCombo)
SELECT_ATTACK(selectEm04Type98Combo, em04Type98Combo, alternateCombo)
SELECT_ATTACK(selectEm04Type99Combo, em04Type99Combo, alternateCombo)
SELECT_ATTACK(selectEm28Combo, em28Combo, alternateCombo)
SELECT_ATTACK(selectEm23Combo, em23Combo, alternateCombo)
SELECT_ATTACK(selectEm23Attack58, em23Attack58, alternateDoubleStrike)
SELECT_ATTACK(selectEm23Special, em23Special, alternateCombo)
SELECT_ATTACK(selectEm23Attack59, em23Attack59, alternateSingleStrike)

SELECT_ATTACK(selectPlayerAttack58, playerAttack58, alternateDoubleStrike)
SELECT_ATTACK(selectEnemyAttack58, enemyAttack58, alternateDoubleStrike)
SELECT_ATTACK(selectEnemyAttack59, slidingStrike, alternateSingleStrike)
SELECT_ATTACK(selectRikimaruSpecial, playerSpecial, selectRikimaruCombo)
SELECT_ATTACK(selectProneStrike, proneStrike, alternateCombo)
SELECT_ATTACK(selectAyameCombo, ayameCombo, alternateCombo)
SELECT_ATTACK(selectAyameSpecial, playerSpecial, selectAyameCombo)
SELECT_ATTACK(selectTesshuCombo, tesshuCombo, alternateCombo)
SELECT_ATTACK(selectTesshuSpecial, playerSpecial, selectTesshuCombo)

// Three combo selectors also check the stick direction when the
// right trigger is held. Alternate equipment bypasses both tests.
#define SELECT_DIRECTIONAL_COMBO(name, normal, directional)      \
    void name(Actor *actor) {                                   \
        switch (actor->attachment->id) {                        \
        default:                                                \
            if ((actor->buttons & RightTrigger) &&               \
                useDirectionalAttack(actor)) {                   \
                actor->updateAction = directional;               \
                directional(actor);                             \
                break;                                          \
            }                                                   \
            actor->updateAction = normal;                        \
            normal(actor);                                      \
            break;                                              \
        case 17: case 21:                                       \
            actor->updateAction = alternateCombo;                \
            alternateCombo(actor);                              \
        }                                                       \
    }

SELECT_DIRECTIONAL_COMBO(selectBs01Combo, bs01Combo, bs01DirectionalAttack)
SELECT_DIRECTIONAL_COMBO(selectBs05Combo, bs05Combo, weaponWaveAction)
SELECT_DIRECTIONAL_COMBO(selectBs08Combo, bs08Combo, bs08DirectionalAttack)

// The default equipment leaves this callback in place.
void selectBs01Attack58(Actor *actor)
{
    switch (actor->attachment->id) {
    default:
        break;
    case 17: case 21:
        actor->updateAction = alternateDoubleStrike;
        alternateDoubleStrike(actor);
    }
}

void selectRikimaruCombo(Actor *actor)
{
    switch (actor->attachment->id) {
    default:
        actor->updateAction = rikimaruCombo;
        rikimaruCombo(actor);
        break;
    case 5:
        actor->updateAction = rikimaruComboWithWeapon5;
        rikimaruComboWithWeapon5(actor);
        break;
    case 17: case 21:
        actor->updateAction = alternateCombo;
        alternateCombo(actor);
    }
}

void selectPlayerAttack59(Actor *actor)
{
    switch (actor->attachment->id) {
    case 5:
        actor->updateAction = slidingStrikeWithWeapon5;
        slidingStrikeWithWeapon5(actor);
        break;
    default:
        actor->updateAction = slidingStrike;
        slidingStrike(actor);
        break;
    case 17: case 21:
        actor->updateAction = alternateSingleStrike;
        alternateSingleStrike(actor);
    }
}
