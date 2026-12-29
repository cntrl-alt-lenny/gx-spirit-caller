#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsBubblemanOrNeoBubbleman(int id) {
    return id == ELEMENTAL_HERO_BUBBLEMAN || id == ELEMENTAL_HERO_NEO_BUBBLEMAN;
}
