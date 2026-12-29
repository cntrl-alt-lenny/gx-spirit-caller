#include "../game/dwc_slots.h"

/* Where the connection of a slot is kept. */
struct Gt2Connection **Dwc_GetConnectionSlot(int slot) {
    return &gDwcConnectionSlots[slot];
}
