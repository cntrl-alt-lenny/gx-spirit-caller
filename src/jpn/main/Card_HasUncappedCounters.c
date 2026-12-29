#include "game/card_ids.h"
#include "../game/card_rules.h"

int Card_HasUncappedCounters(int x) {
    switch (x) {
    case 0x16fe:
    case 0x1837:
    case 0x18f8:
    case 0x1913:
    case 0x1962:
    case ANCIENT_GEAR_CASTLE:
    case 0x19bf:
    case MIRACLE_JURASSIC_EGG:
        return 1;
    case CLOCK_TOWER_PRISON:
        return 1;
    default:
        return 0;
    }
}
