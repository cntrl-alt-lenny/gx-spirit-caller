#include "game/ov002_effect_cards.h"
#include "../game/card_rules.h"
#include "game/card_ids.h"

int Card_GetLvFamily(int id) {
    switch (id) {
    case 6097:
    case 6178:
    case 6238:
    case 6319:
        return 1;
    case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
    case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
    case HORUS_THE_BLACK_FLAME_DRAGON_LV8:
        return 2;
    case 6101:
    case 6102:
        return 3;
    case MYSTIC_SWORDSMAN_LV2:
    case MYSTIC_SWORDSMAN_LV4:
    case MYSTIC_SWORDSMAN_LV6:
        return 4;
    case ARMED_DRAGON_LV3:
    case ARMED_DRAGON_LV5:
    case ARMED_DRAGON_LV7:
    case ARMED_DRAGON_LV10:
        return 5;
    case SILENT_SWORDSMAN_LV3:
    case SILENT_SWORDSMAN_LV5:
    case SILENT_SWORDSMAN_LV7:
        return 6;
    case SILENT_MAGICIAN_LV4:
    case SILENT_MAGICIAN_LV8:
        return 7;
    case WINGED_KURIBOH_LV10:
        return 8;
    case 6870:
    case 6871:
    case 6872:
        return 9;
    case 6876:
    case 6877:
    case 6878:
        return 10;
    default:
        return 0;
    }
}
