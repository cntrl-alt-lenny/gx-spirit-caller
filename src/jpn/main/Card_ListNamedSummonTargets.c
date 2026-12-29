#include "game/ov002_effect_cards.h"
#include "../game/card_rules.h"

int Card_ListNamedSummonTargets(int card, int *out) {
    int tmp[2];

    if (out == 0) {
        out = tmp;
    }
    switch (card) {
    case 0x17d1:
        out[0] = 0x1822;
        return 1;
    case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
        out[0] = HORUS_THE_BLACK_FLAME_DRAGON_LV6;
        return 1;
    case HORUS_THE_BLACK_FLAME_DRAGON_LV6:
        out[0] = HORUS_THE_BLACK_FLAME_DRAGON_LV8;
        return 1;
    case HORUS_THE_BLACK_FLAME_DRAGON_LV8:
        out[0] = HORUS_THE_BLACK_FLAME_DRAGON_LV6;
        return 1;
    case 0x17d5:
        out[0] = 0x17d6;
        return 1;
    case 0x17d6:
        out[0] = 0x17d5;
        return 1;
    case MYSTIC_SWORDSMAN_LV2:
        out[0] = MYSTIC_SWORDSMAN_LV4;
        return 1;
    case MYSTIC_SWORDSMAN_LV4:
        out[0] = MYSTIC_SWORDSMAN_LV6;
        return 1;
    case ARMED_DRAGON_LV3:
        out[0] = ARMED_DRAGON_LV5;
        return 1;
    case ARMED_DRAGON_LV5:
        out[0] = ARMED_DRAGON_LV7;
        return 1;
    case ARMED_DRAGON_LV7:
        out[0] = ARMED_DRAGON_LV5;
        return 1;
    case SILENT_SWORDSMAN_LV3:
        out[0] = SILENT_SWORDSMAN_LV5;
        return 1;
    case SILENT_SWORDSMAN_LV5:
        out[0] = SILENT_SWORDSMAN_LV7;
        return 1;
    case SILENT_SWORDSMAN_LV7:
        out[0] = SILENT_SWORDSMAN_LV5;
        return 1;
    case SILENT_MAGICIAN_LV4:
        out[0] = SILENT_MAGICIAN_LV8;
        return 1;
    case SILENT_MAGICIAN_LV8:
        out[0] = SILENT_MAGICIAN_LV4;
        return 1;
    case 0x1822:
        out[0] = 0x17d1;
        out[1] = 0x185e;
        return 2;
    case MYSTIC_SWORDSMAN_LV6:
        break;
    case 0x185e:
        out[0] = 0x1822;
        out[1] = 0x18af;
        return 2;
    case 0x18af:
        out[0] = 0x185e;
        return 1;
    case WINGED_KURIBOH_LV10:
        break;
    case ARMED_DRAGON_LV10:
        out[0] = ARMED_DRAGON_LV7;
        return 1;
    case CHRYSALIS_DOLPHIN:
        out[0] = NEO_SPACIAN_AQUA_DOLPHIN;
        return 1;
    case 0x1ad6:
        out[0] = 0x1ad7;
        return 1;
    case 0x1ad7:
        out[0] = 0x1ad6;
        out[1] = 0x1ad8;
        return 2;
    case 0x1ad8:
        out[0] = 0x1ad7;
        return 1;
    case 0x1adc:
        out[0] = 0x1add;
        return 1;
    case 0x1add:
        out[0] = 0x1adc;
        out[1] = 0x1ade;
        return 2;
    case 0x1ade:
        out[0] = 0x1add;
        return 1;
    }
    return 0;
}
