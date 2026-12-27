#include "game/card_ids.h"

int Card_IsDestinyHero(int id) {
    switch (id) {
    case 6658:
    case 6659:
    case 6660:
    case DESTINY_HERO_DREADMASTER:
    case 6752:
    case DESTINY_HERO_DASHER:
    case 6754:
    case 6755:
    case DESTINY_HERO_FEAR_MONGER:
    case 6757:
    case 6949:
        return 1;
    }
    return 0;
}
