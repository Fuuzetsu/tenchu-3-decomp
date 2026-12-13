#include "item_use.h"

// Action 90 rebuilds its own table on the stack. The equipment slots
// are handled by action 84. Use the item code without a bounds check.
void dispatchItemAction(Actor *actor)
{
    ActorAction actions[60];
    actions[0] = useGrapple;
    actions[1] = useIronSpike;
    actions[2] = useRetrievingHook;
    actions[3] = useHealingPotion;
    actions[4] = useAntidote;
    actions[5] = useShuriken;
    actions[6] = useNeedle;
    actions[7] = useBlowpipe;
    actions[8] = useCaltrop;
    actions[9] = useGrenade;
    actions[10] = useMine;
    actions[11] = useSmokeBomb;
    actions[12] = usePoisonedRice;
    actions[13] = useColoredRice;
    actions[14] = useStrengthPotion;
    actions[15] = useKaryuScroll;
    actions[16] = 0;
    actions[17] = useCamouflageScroll;
    actions[18] = useFireArrow;
    actions[19] = 0;
    actions[20] = useDisguise;
    actions[21] = 0;
    actions[22] = useRevival;
    actions[23] = useSpreadShot;
    actions[24] = useDogWhistle;
    actions[25] = useMagazine;
    actions[26] = useBambooGun;
    actions[27] = useSpreadShot;
    actions[28] = 0;
    actions[29] = useDisguise;
    actions[30] = usePinwheel;
    actions[31] = 0;
    actions[32] = 0;
    actions[33] = 0;
    actions[34] = 0;
    actions[35] = 0;
    actions[36] = 0;
    actions[37] = 0;
    actions[38] = 0;
    actions[39] = 0;
    actions[40] = 0;
    actions[41] = useTrap;
    actions[42] = useFireworks;
    actions[43] = useCharm;
    actions[44] = 0;
    actions[45] = 0;
    actions[46] = useEgg;
    actions[47] = 0;
    actions[48] = useRiceBall;
    actions[49] = 0;
    actions[50] = usePowderBox;
    actions[51] = useScroll51;
    actions[52] = 0;
    actions[53] = 0;
    actions[54] = 0;
    actions[55] = 0;
    actions[56] = 0;
    actions[57] = 0;
    actions[58] = useLongevityPotion;
    actions[59] = useFlashBomb;
    actor->updateAction = actions[actor->actionItemCode - ItemCodeBase];
    actor->updateAction(actor);
}
