#include "game/ov002_decision_cards.h"
#include "../game/card_tests.h"

int Card_IsBatteryman(int card) {
    switch (card) {
    case 0x18C3:
    case BATTERYMAN_C:
    case BATTERYMAN_D:
        return 1;
    }
    return 0;
}
