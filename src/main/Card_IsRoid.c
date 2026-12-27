#include "game/card_ids.h"

int Card_IsRoid(int id) {
    switch (id) {
    case DARK_JEROID:
    case 6383:
    case 6384:
    case 6385:
    case STEAMROID:
    case DRILLROID:
    case 6388:
    case 6389:
    case 6394:
    case UFOROID_FIGHTER:
    case 6644:
    case 6736:
    case SUBMARINEROID:
    case 6739:
    case 6742:
    case 6744:
    case 6745:
    case VEHICROID_CONNECTION_ZONE:
        return 1;
    }
    return 0;
}
