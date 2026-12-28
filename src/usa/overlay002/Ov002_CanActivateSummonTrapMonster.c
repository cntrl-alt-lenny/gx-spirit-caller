#include "../game/ov002_effect_steps.h"

extern int Ov002_FindFreeMonsterZoneUncapped(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAllowed(int unused0, int unused1);
extern int Ov002_IsSummonAttributeValueAllowed(int player, int attribute);

int Ov002_CanActivateSummonTrapMonster(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int type;
    int attribute;

    if (Ov002_FindFreeMonsterZoneUncapped(effect->player) < 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    switch (effect->id) {
    case EMBODIMENT_OF_APOPHIS:
        type = 0x14;
        attribute = 5;
        break;
    case METAL_REFLECT_SLIME:
        type = 0xe;
        attribute = 3;
        break;
    case STRONGHOLD_THE_MOVING_FORTRESS:
        type = 7;
        attribute = 5;
        break;
    case 0x1aca:
        type = 7;
        attribute = 5;
        break;
    case 0x172f:
        type = 2;
        attribute = 2;
        break;
    }
    if (Ov002_IsSummonTypeAllowed(effect->player, type) == 0) {
        return 0;
    }
    if (Ov002_IsSummonAttributeValueAllowed(effect->player, attribute) != 0) {
        return 1;
    }
    return 0;
}
