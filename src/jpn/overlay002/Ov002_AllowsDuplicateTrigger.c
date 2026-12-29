#include "game/card_ids.h"
#include "../game/ov002_events.h"

/* Ov002_AllowsDuplicateTrigger: may this card stand in the effect list twice for the same copy? All but
 * Forest Guard Green Baboon may. */
int Ov002_AllowsDuplicateTrigger(int id) {
    switch (id) {
    case FOREST_GUARD_GREEN_BABOON:
        return 0;
    default:
        return 1;
    }
}
