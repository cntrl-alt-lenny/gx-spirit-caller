extern void *gDwcConnectionSlots[]; /* the connections, by slot */

/* Where the connection of a slot is kept. */
void **func_020467e4(int slot) {
    return &gDwcConnectionSlots[slot];
}
