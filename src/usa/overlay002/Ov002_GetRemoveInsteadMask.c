#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"

int Ov002_GetRemoveInsteadMask(void) {
    int flags = 0;
    if (Ov002_CountActiveCards(BANISHER_OF_THE_LIGHT) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(0x1a27) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(MACRO_COSMOS) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(DIMENSIONAL_FISSURE) != 0) {
        flags |= 2;
    }
    if (Ov002_CountActiveCardsOf(0, 0x1444, -1) != 0) {
        flags |= 4;
    }
    if (Ov002_CountActiveCardsOf(1, 0x1444, -1) != 0) {
        flags |= 8;
    }
    return flags;
}
