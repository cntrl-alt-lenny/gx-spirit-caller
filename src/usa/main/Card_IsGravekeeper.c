#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsGravekeeper(int id) {
    switch (id) {
    case GRAVEKEEPERS_SERVANT:
    case 5509:
    case 5510:
    case 5511:
    case GRAVEKEEPER_S_SPEAR_SOLDIER:
    case 5513:
    case 5514:
    case 5515:
    case 5516:
    case GRAVEKEEPERS_ASSAILANT:
        return 1;
    }
    return 0;
}
