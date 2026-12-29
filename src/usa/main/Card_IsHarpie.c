#include "game/ov002_decision_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsHarpie(int id) {
    switch (id) {
    case HARPIE_LADY:
    case HARPIE_LADY_SISTERS:
    case HARPIE_S_PET_DRAGON:
    case HARPIES_FEATHER_DUSTER:
    case CYBER_HARPIE_LADY:
    case 6175:
    case HARPIE_LADY_1:
    case HARPIE_LADY_2:
    case HARPIE_LADY_3:
    case HARPIES_HUNTING_GROUND:
        return 1;
    }
    return 0;
}
