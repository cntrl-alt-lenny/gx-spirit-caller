#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsChrysalis(int card) {
    switch (card) {
    case CHRYSALIS_DOLPHIN:
        return 1;
    }
    return 0;
}
