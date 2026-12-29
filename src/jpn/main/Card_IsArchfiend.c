#include "game/ov002_ai_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsArchfiend(int id) {
    switch (id) {
    case SUMMONED_SKULL:
    case 4208:
    case B_SKULL_DRAGON:
    case 4267:
    case AXE_OF_DESPAIR:
    case TOON_SUMMONED_SKULL:
    case 4789:
    case ARCHFIEND_OF_GILFER:
    case 5185:
    case 5303:
    case 5325:
    case FIEND_SKULL_DRAGON:
    case 5722:
    case 5762:
    case 5772:
    case 5773:
    case 5774:
    case 5775:
    case 5776:
    case 5777:
    case SKULL_ARCHFIEND_OF_LIGHTNING:
    case ARCHFIENDS_OATH:
    case ARCHFIEND_S_ROAR:
    case 6417:
        return 1;
    }
    return 0;
}
