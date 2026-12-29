#include "../game/card_tests.h"

int Card_IsThreePartMonsterGroup(int card) {
    switch (card) {
    case 0x189e:
    case 0x189f:
    case 0x18a0:
    case 0x18a4:
        return 1;
    }
    return 0;
}
