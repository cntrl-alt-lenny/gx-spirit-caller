#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/card_monster.h"

int Card_GetMonsterVisualId(int value) {
    switch (value) {
    case BLUE_EYES_WHITE_DRAGON_0FA6: return 0xfa7;
    case OBNOXIOUS_CELTIC_GUARD: return 0xfcf;
    case KURIBOH_TOKEN: return 0xfe0;
    case OJAMA_TOKEN_1672: return 0x16b4;
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING: return 0x1112;
    case ENRAGED_BATTLE_OX: return 0xfc0;
    case LAMB_TOKEN_1731: return 0x154f;
    case TRICKY_TOKEN: return 0x1806;
    case 0x19ed: return 0x14fc;
    case SWIFT_GAIA_THE_FIERCE_KNIGHT: return 0xfcc;
    case SKULL_ARCHFIEND_OF_LIGHTNING: return 0xfbc;
    case DARK_MAGICIAN_OF_CHAOS: return 0x1278;
    case THE_UNHAPPY_GIRL: return 0x130b;
    case LAMB_TOKEN: return 0x14f9;
    case MOAI_INTERCEPTOR_CANNONS: return 0x11a9;
    case OJAMA_TOKEN_1670: return 0x1681;
    case OJAMA_TOKEN_1671: return 0x16b3;
    default: return value;
    }
}
