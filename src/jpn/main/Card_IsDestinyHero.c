#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsDestinyHero(int id) {
    switch (id) {
    case 6658:
    case DESTINY_HERO_CAPTAIN_TENACIOUS:
    case DESTINY_HERO_DIAMOND_DUDE:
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
