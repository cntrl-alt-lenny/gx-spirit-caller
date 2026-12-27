#include "game/card_ids.h"

int Card_IsNinja(int id) {
    switch (id) {
    case 4475:
    case 5816:
    case STRIKE_NINJA:
    case 5972:
    case NINJA_GRANDMASTER_SASUKE:
    case 6334:
        return 1;
    default:
        return 0;
    }
}
