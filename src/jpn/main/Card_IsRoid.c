#include "game/ov002_display_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsRoid(int id) {
    switch (id) {
    case DARK_JEROID:
    case 6383:
    case 6384:
    case GYROID:
    case STEAMROID:
    case DRILLROID:
    case UFOROID:
    case 6389:
    case STEAM_GYROID:
    case UFOROID_FIGHTER:
    case 6644:
    case 6736:
    case SUBMARINEROID:
    case SUPER_VEHICROID_JUMBO_DRILL:
    case 6742:
    case 6744:
    case 6745:
    case VEHICROID_CONNECTION_ZONE:
        return 1;
    }
    return 0;
}
