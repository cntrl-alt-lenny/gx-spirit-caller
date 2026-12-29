#include "game/card_ids.h"
#include "../game/card_rules.h"

int Card_AllowsFusionSummon(int cardId) {
    switch (cardId) {
    case XY_DRAGON_CANNON:
    case XYZ_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case YZ_TANK_DRAGON:
    case 0x1953:
    case 0x1954:
    case 0x1a6d:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 0;
    }
    return 1;
}
