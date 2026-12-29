#include "game/ov002_effect_cards.h"
#include "../game/card_tests.h"

int Card_IsPhantomBeast(int card) {
    switch (card) {
    case GAZELLE_THE_KING_OF_MYTHICAL_BEASTS:
    case CHIMERA_THE_FLYING_MYTHICAL_BEAST:
    case 0x1b2a:
    case 0x1b2b:
    case 0x1b2c:
    case 0x1b2d:
        return 1;
    }
    return 0;
}
