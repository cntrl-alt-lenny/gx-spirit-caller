#include "../game/ov002_battle.h"
#include "game/card_ids.h"

enum { TYPE_ZOMBIE = 2, TYPE_MACHINE = 7 };
enum { ATTR_WATER = 3, ATTR_EARTH = 5 };

extern int Ov002_FindFreeMonsterZoneUncapped(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAllowed(int unused0, int unused1);
extern int Ov002_IsSummonAttributeValueAllowed(int player, int attribute);

int Ov002_CanActivateSummonTrapMonster(Ov002Effect *effect, Ov002Effect *previous) {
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
        type = 20;
        attribute = ATTR_EARTH;
        break;
    case METAL_REFLECT_SLIME:
        type = 14;
        attribute = ATTR_WATER;
        break;
    case STRONGHOLD_THE_MOVING_FORTRESS:
        type = TYPE_MACHINE;
        attribute = ATTR_EARTH;
        break;
    case 0x1aca:
        type = TYPE_MACHINE;
        attribute = ATTR_EARTH;
        break;
    case 0x172f:
        type = TYPE_ZOMBIE;
        attribute = ATTR_DARK;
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
