#include "game/card_ids.h"

int Card_IsOjama(int id) {
    switch (id) {
    case 5738:
    case OJAMA_TOKEN_1670:
    case OJAMA_TOKEN_1671:
    case OJAMA_TOKEN_1672:
    case 5761:
    case 5811:
    case 5812:
    case 5839:
    case OJAMA_KING:
    case OJAMUSCLE:
    case 6470:
        return 1;
    }
    return 0;
}
