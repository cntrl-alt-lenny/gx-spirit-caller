#include "game/card_ids.h"
#include "../game/card_rules.h"

int Card_AllowsSpecialSummonResponse(int a) {
    switch (a) {
    case THE_FIEND_MEGACYBER:
    case GILASAURUS:
    case XY_DRAGON_CANNON:
    case XYZ_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case YZ_TANK_DRAGON:
    case 0x164c:
    case THE_TRICKY:
    case CYBER_DRAGON:
    case ELEMENTAL_HERO_BUBBLEMAN:
    case 0x1953:
    case 0x1954:
    case 0x196b:
    case 0x196c:
    case 0x196d:
    case 0x196e:
    case 0x19aa:
    case HELIOS_DUO_MEGISTUS:
    case HELIOS_TRIS_MEGISTUS:
    case 0x1a6d:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 1;
    }
    return Card_GetSpecialSummonOnlyKind(a) <= 2;
}
