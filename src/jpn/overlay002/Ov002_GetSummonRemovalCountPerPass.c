#include "../game/ov002_summon.h"
#include "../game/ov002_summon_materials.h"

int Ov002_GetSummonRemovalCountPerPass(int cardId) {
    switch (cardId) {
    case DARK_NECROFEAR:
        return 3;
    case 0x1483:
    case 0x16c6:
    case 0x19ca:
        return 2;
    case 0x1484:
    case 0x1485:
    case 0x1486:
    case 0x1487:
    case INFERNO:
    case GIGANTES:
    case 0x16c8:
    case CHAOS_SORCERER:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
    case 0x18b4:
        return 1;
    default:
        return 0;
    }
}
