#include "game/card_ids.h"
#include "../game/card_properties.h"
#include "../game/card_tests.h"

int Card_MatchesPolymerization(int card) {
    return Card_HasSameName(POLYMERIZATION, card);
}
