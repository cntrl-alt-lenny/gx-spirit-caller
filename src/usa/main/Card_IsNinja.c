#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsNinja(int id) {
    switch (id) {
    case ARMED_NINJA:
    case CRIMSON_NINJA:
    case STRIKE_NINJA:
    case 5972:
    case NINJA_GRANDMASTER_SASUKE:
    case 6334:
        return 1;
    default:
        return 0;
    }
}
