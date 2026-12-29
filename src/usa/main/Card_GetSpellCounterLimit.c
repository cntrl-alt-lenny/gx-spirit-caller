#include "game/ov002_effect_cards.h"
#include "../game/card_rules.h"

int Card_GetSpellCounterLimit(int card) {
    switch (card) {
    case HANNIBAL_NECROMANCER: return 1;
    case 0x1610: return 3;
    case SKILLED_DARK_MAGICIAN: return 3;
    case 0x1615: return 0xff;
    case BREAKER_THE_MAGICAL_WARRIOR: return 1;
    case ROYAL_MAGICAL_LIBRARY: return 3;
    case PITCH_BLACK_POWER_STONE: return 0xff;
    case 0x1695: return 0xff;
    case TOWER_OF_BABEL: return 0xff;
    case 0x186a: return 0xff;
    case SILENT_MAGICIAN_LV4: return 5;
    case 0x1983: return 0xff;
    default: return 0;
    }
}
