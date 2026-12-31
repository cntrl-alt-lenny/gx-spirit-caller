#include "../game/ov011_core.h"

/* The Duel Academy and the Red Dorm have scenes of their own. */
int Ov011_IsPlaceWithScene(int slot) {
    if (Ov011_GetSlotKind(slot) == SLOT_PLACE) {
        switch (Ov011_GetSlotPlace(slot)) {
        case PLACE_DUEL_ACADEMY:
        case PLACE_RED_DORM:
            return 1;
        }
    }
    return 0;
}
