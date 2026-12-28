#include "game/card_ids.h"
#include "../game/ov002_effect.h"

/* Bit 0 marks the effect player's hand, bit 1 the other hand. */
int Ov002_GetDiscardSides(Ov002Effect *effect) {
    switch (effect->id) {
    case 0x12cc:
    case 0x12fa:
    case 0x1769:
    case 0x1970:
    case TREASURE_MAP:
        return 1;
    case 0x1209:
    case 0x1324:
    case 0x1325:
    case 0x1509:
    case 0x150d:
    case DROP_OFF:
    case HELPOEMER:
    case 0x176c:
    case THESTALOS_THE_FIRESTORM_MONARCH:
        return 2;
    case 0x199b:
        if (effect->category == 3) {
            return 2;
        }
        break;
    case 0x11f5:
    case 0x12d5:
    case RIGRAS_LEEVER:
    case 0x14e8:
    case 0x15a4:
    case 0x17a8:
    case 0x1803:
    case 0x1b5a:
        return 3;
    }
    return 0;
}
