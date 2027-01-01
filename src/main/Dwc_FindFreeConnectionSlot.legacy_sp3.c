#include "game/dwc_slots.h"

/* The first free place in gDwcConnectionSlots, or -1. */
int Dwc_FindFreeConnectionSlot(void) {
    int i;
    for (i = 0; i < 0x20; i++) {
        if (gDwcConnectionSlots[i] == 0) {
            return i;
        }
    }
    return -1;
}
