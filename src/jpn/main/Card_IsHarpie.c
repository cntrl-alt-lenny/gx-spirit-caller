#include "game/card_ids.h"

int Card_IsHarpie(int id) {
    switch (id) {
    case HARPIE_LADY:
    case HARPIE_LADY_SISTERS:
    case 4392:
    case 4678:
    case 5239:
    case 6175:
    case 6186:
    case 6187:
    case HARPIE_LADY_3:
    case HARPIES_HUNTING_GROUND:
        return 1;
    }
    return 0;
}
