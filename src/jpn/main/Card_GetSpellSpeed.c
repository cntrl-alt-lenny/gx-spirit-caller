#include "game/card_ids.h"
#include "../game/card_properties.h"
#include "../game/card_rules.h"

int Card_GetSpellSpeed(int id) {
    unsigned int type = Card_GetType(id);
    unsigned int attr = Card_GetIcon(id);
    switch (type) {
    case 0x17:
        return attr == 1 ? 3 : 2;
    case 0x16:
        return attr == 5 ? 2 : 1;
    }
    switch (id) {
    case KURIBOH:
    case SANGA_OF_THE_THUNDER:
    case KAZEJIN:
    case SUIJIN:
    case INJECTION_FAIRY_LILY:
    case 0x148c:
    case 0x14b6:
    case 0x14c7:
    case 0x158a:
    case 0x1594:
    case DARK_PALADIN:
    case 0x168f:
    case STRIKE_NINJA:
    case SKULL_DESCOVERY_KNIGHT:
    case 0x1774:
    case BLUE_EYES_SHINING_DRAGON:
    case 0x17c6:
    case HORUS_THE_BLACK_FLAME_DRAGON_LV8:
    case 0x183a:
    case WINGED_KURIBOH_LV10:
    case 0x1936:
    case 0x1a24:
    case 0x1a25:
    case 0x1a60:
    case 0x1aac:
    case 0x1b2c:
    case 0x1b44:
        return 2;
    }
    return 1;
}


