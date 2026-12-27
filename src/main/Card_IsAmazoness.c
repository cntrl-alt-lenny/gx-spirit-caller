#include "game/card_ids.h"

int Card_IsAmazoness(int id) {
    switch (id) {
    case 5182:
    case 5195:
    case 5284:
    case AMAZONESS_ARCHERS:
    case 5291:
    case 5295:
    case 5296:
    case 5645:
    case 5646:
    case AMAZONESS_TIGER:
        return 1;
    default:
        return 0;
    }
}
