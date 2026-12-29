#include "../game/ov002_effect.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_costs.h"

typedef unsigned short u16;
typedef unsigned int u32;

int Ov002_GetSpellCounterCost(Ov002Effect *effect)
{
    switch (effect->id) {
    case HANNIBAL_NECROMANCER:
    case BREAKER_THE_MAGICAL_WARRIOR:
        return 1;
    case 0x1615:
    case MIRACLE_RESTORING:
    case ANTI_SPELL:
        return 2;
    case 0x1610:
    case SKILLED_DARK_MAGICIAN:
    case ROYAL_MAGICAL_LIBRARY:
    case 0x1695:
        return 3;
    case MEGA_TON_MAGICAL_CANNON:
        return 10;
    }
    return 0;
}
