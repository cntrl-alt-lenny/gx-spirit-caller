#include "../game/ov002_effect.h"
#include "game/ov002_effect_cards.h"

typedef unsigned short u16;
typedef unsigned int u32;

int Ov002_GetSpellCounterCost(Ov002Effect *p)
{
    switch (p->id) {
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
    case 0x162d:
        return 10;
    }
    return 0;
}
