#include "game/card_ids.h"
#include "../game/card_properties.h"
#include "../game/card_tests.h"

int Card_MatchesBlueEyesWhiteDragon(int card) {
    return Card_HasSameName(BLUE_EYES_WHITE_DRAGON_0FA7, card);
}
