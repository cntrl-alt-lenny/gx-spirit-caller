#include "game/card_ids.h"
#include "../game/ov002_events.h"

/* The card ID determines which die rolls negate the effect. */

int Ov002_MatchesArchfiendDieRoll(int id, int roll) {
    switch (id) {
    case 0x168c:
    case 0x168d:
    case 0x168f:
        return roll == 3;
    case 0x1690:
    case 0x1691:
        return roll == 2 || roll == 5;
    case 0x168e:
    case SKULL_ARCHFIEND_OF_LIGHTNING: {
        unsigned int b = roll - 1;
        int r = 0;
        if (b > 5) {
            return r;
        }
        if ((1 << b) & 37) {
            r = 1;
        }
        return r;
    }
    default:
        return 0;
    }
}
