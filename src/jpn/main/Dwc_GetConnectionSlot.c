extern struct Gt2Connection *gDwcConnectionSlots[32]; /* the connections, by slot */

/* Where the connection of a slot is kept. */
struct Gt2Connection **Dwc_GetConnectionSlot(int slot) {
    return &gDwcConnectionSlots[slot];
}
