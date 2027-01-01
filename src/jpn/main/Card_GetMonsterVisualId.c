#include "game/card_ids.h"
#include "../game/card_monster.h"

int Card_GetMonsterVisualId(int value) {
    switch (value) {
    case BLUE_EYES_WHITE_DRAGON_0FA6: return BLUE_EYES_WHITE_DRAGON_0FA7;
    case OBNOXIOUS_CELTIC_GUARD: return CELTIC_GUARDIAN;
    case KURIBOH_TOKEN: return KURIBOH;
    case OJAMA_TOKEN_1672: return OJAMA_BLACK;
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING: return BLACK_LUSTER_SOLDIER;
    case ENRAGED_BATTLE_OX: return BATTLE_OX;
    case LAMB_TOKEN_1731: return SHEEP_TOKEN_154F;
    case TRICKY_TOKEN: return THE_TRICKY;
    case 0x19ed: return GRADIUS_OPTION;
    case SWIFT_GAIA_THE_FIERCE_KNIGHT: return GAIA_THE_FIERCE_KNIGHT;
    case SKULL_ARCHFIEND_OF_LIGHTNING: return SUMMONED_SKULL;
    case DARK_MAGICIAN_OF_CHAOS: return MAGICIAN_OF_BLACK_CHAOS;
    case THE_UNHAPPY_GIRL: return THE_UNHAPPY_MAIDEN;
    case LAMB_TOKEN: return SHEEP_TOKEN;
    case MOAI_INTERCEPTOR_CANNONS: return THE_STATUE_OF_EASTER_ISLAND;
    case OJAMA_TOKEN_1670: return OJAMA_GREEN;
    case OJAMA_TOKEN_1671: return OJAMA_YELLOW;
    default: return value;
    }
}
