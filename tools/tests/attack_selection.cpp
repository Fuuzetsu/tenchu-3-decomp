#include "attack_selection.h"
#include "settings.h"
#include "view.h"
#include "weapon_wave.h"
#include <cassert>
#include <initializer_list>

unsigned short releaseLanguage;
static Actor fighter;
static ActorAttachment weapon;
static Camera camera, *view = &camera;
static ActorAction called;
static int calls;

// Selection calls the new callback immediately. The animation itself
// runs in the character-specific attack code.
#define MOTION(name)                         \
    void name(Actor *actor) {                \
        assert(actor == &fighter);           \
        assert(actor->updateAction == name); \
        called = name;                       \
        ++calls;                             \
    }

MOTION(airAttack)
MOTION(alternateCombo)
MOTION(alternateDoubleStrike)
MOTION(alternateSingleStrike)
MOTION(ayameCombo)
MOTION(bs01Combo)
MOTION(bs01DirectionalAttack)
MOTION(bs02Attack58)
MOTION(bs02Combo)
MOTION(bs02Special)
MOTION(bs05Combo)
MOTION(bs05Strike)
MOTION(bs06AirAttack)
MOTION(bs06Attack58)
MOTION(bs06Special)
MOTION(bs08Attack59)
MOTION(bs08Combo)
MOTION(bs08DirectionalAttack)
MOTION(bs08Special)
MOTION(bs10Attack59)
MOTION(bs18Attack58)
MOTION(bs18Attack59)
MOTION(bs18Combo)
MOTION(bs18Grab)
MOTION(bs19Attack58)
MOTION(bs19Attack59)
MOTION(bs19Combo)
MOTION(bs21Attack58)
MOTION(bs21Attack59)
MOTION(bs21Combo)
MOTION(bs21Grab)
MOTION(bs22Attack58)
MOTION(bs22Attack59)
MOTION(bs22Combo)
MOTION(bs22Grab)
MOTION(em04Special)
MOTION(em04Type98Combo)
MOTION(em04Type99Combo)
MOTION(em23Attack58)
MOTION(em23Attack59)
MOTION(em23Combo)
MOTION(em23Special)
MOTION(em28Combo)
MOTION(enemyAttack58)
MOTION(playerAttack58)
MOTION(playerSpecial)
MOTION(proneStrike)
MOTION(rikimaruCombo)
MOTION(rikimaruComboWithWeapon5)
MOTION(slidingStrike)
MOTION(slidingStrikeWithWeapon5)
MOTION(standardEnemyGrab)
MOTION(tesshuCombo)
MOTION(weaponWaveAction)

struct Selection {
    ActorAction select, normal, alternate;
};

static const Selection selections[] = {
    {selectBs02Special, bs02Special, alternateCombo},
    {selectBs02Combo, bs02Combo, alternateCombo},
    {selectBs02Attack58, bs02Attack58, alternateDoubleStrike},
    {selectBs05Attack58, weaponWaveAction, alternateDoubleStrike},
    {selectBs05Special, bs05Strike, alternateCombo},
    {selectBs05Attack59, bs05Strike, alternateSingleStrike},
    {selectBs06Attack58, bs06Attack58, alternateDoubleStrike},
    {selectBs06Special, bs06Special, alternateCombo},
    {selectBs06AirAttack, bs06AirAttack, airAttack},
    {selectBs18Attack58, bs18Attack58, alternateDoubleStrike},
    {selectBs18Grab, bs18Grab, standardEnemyGrab},
    {selectBs18Combo, bs18Combo, alternateCombo},
    {selectBs18Attack59, bs18Attack59, alternateSingleStrike},
    {selectBs08Attack59, bs08Attack59, alternateSingleStrike},
    {selectBs08Special, bs08Special, alternateCombo},
    {selectBs10Attack59, bs10Attack59, alternateSingleStrike},
    {selectBs19Attack59, bs19Attack59, alternateSingleStrike},
    {selectBs19Attack58, bs19Attack58, alternateDoubleStrike},
    {selectBs19Combo, bs19Combo, alternateCombo},
    {selectBs21Grab, bs21Grab, standardEnemyGrab},
    {selectBs21Combo, bs21Combo, alternateCombo},
    {selectBs21Attack59, bs21Attack59, alternateSingleStrike},
    {selectBs21Attack58, bs21Attack58, alternateDoubleStrike},
    {selectBs22Grab, bs22Grab, standardEnemyGrab},
    {selectBs22Combo, bs22Combo, alternateCombo},
    {selectBs22Attack59, bs22Attack59, alternateSingleStrike},
    {selectBs22Attack58, bs22Attack58, alternateDoubleStrike},
    {selectEm04Special, em04Special, alternateCombo},
    {selectEm04Type98Combo, em04Type98Combo, alternateCombo},
    {selectEm04Type99Combo, em04Type99Combo, alternateCombo},
    {selectEm28Combo, em28Combo, alternateCombo},
    {selectEm23Combo, em23Combo, alternateCombo},
    {selectEm23Attack58, em23Attack58, alternateDoubleStrike},
    {selectEm23Special, em23Special, alternateCombo},
    {selectEm23Attack59, em23Attack59, alternateSingleStrike},
    {selectPlayerAttack58, playerAttack58, alternateDoubleStrike},
    {selectEnemyAttack58, enemyAttack58, alternateDoubleStrike},
    {selectEnemyAttack59, slidingStrike, alternateSingleStrike},
    {selectRikimaruSpecial, playerSpecial, alternateCombo},
    {selectProneStrike, proneStrike, alternateCombo},
    {selectAyameCombo, ayameCombo, alternateCombo},
    {selectAyameSpecial, playerSpecial, alternateCombo},
    {selectTesshuCombo, tesshuCombo, alternateCombo},
    {selectTesshuSpecial, playerSpecial, alternateCombo}
};

static void expect(ActorAction select, int id, ActorAction result)
{
    weapon.id = id;
    calls = 0;
    called = nullptr;
    fighter.updateAction = select;
    select(&fighter);
    if (!result) {
        assert(!called && !calls && fighter.updateAction == select);
        return;
    }
    assert(called == result && calls == 1);
    weapon.id = id == 17 ? 0 : 17;
    fighter.updateAction(&fighter);
    assert(called == result && calls == 2);
}

int main()
{
    const float pi = 3.1415927f;
    fighter.attachment = &weapon;
    for (int id : {0, 4, 5, 17, 21, 22}) {
        bool alternate = id == 17 || id == 21;
        for (const Selection &s : selections)
            expect(s.select, id, alternate ? s.alternate : s.normal);
        expect(selectRikimaruCombo, id, alternate ? alternateCombo :
               id == 5 ? rikimaruComboWithWeapon5 : rikimaruCombo);
        expect(selectPlayerAttack59, id, alternate ? alternateSingleStrike :
               id == 5 ? slidingStrikeWithWeapon5 : slidingStrike);
        expect(selectBs01Attack58, id, alternate ? alternateDoubleStrike : nullptr);
    }

    // Below the stick threshold the camera is never consulted.
    fighter.stickSpeed = 1;
    assert(!useDirectionalAttack(&fighter));
    fighter.stickSpeed = 2;
    fighter.cameraSlot = &view;
    fighter.lighting.rotation.y = pi;
    fighter.lastStickHeading = pi - 0.5f;
    assert(!attackStickBeyond(&fighter, 0.5f));
    assert(attackStickBeyond(&fighter, 0.49f));
    assert(!useReverseAttack(&fighter));

    const Selection directional[] = {
        {selectBs01Combo, bs01Combo, bs01DirectionalAttack},
        {selectBs05Combo, bs05Combo, weaponWaveAction},
        {selectBs08Combo, bs08Combo, bs08DirectionalAttack}
    };
    for (const Selection &s : directional) {
        releaseLanguage = English;
        fighter.buttons = 0;
        expect(s.select, 0, s.normal);
        fighter.buttons = RightTrigger;
        expect(s.select, 0, s.alternate);
        expect(s.select, 17, alternateCombo);
        expect(s.select, 21, alternateCombo);
        releaseLanguage = Japanese;
        expect(s.select, 0, s.normal);
        camera.angles.y = pi;
        assert(useReverseAttack(&fighter));
        expect(s.select, 0, s.alternate);
        camera.angles.y = 0;
    }
}
