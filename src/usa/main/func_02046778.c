extern void *gDwcConnectionSlots[]; /* the connections, by slot */

/* Where the connection of a slot is kept. */
void **func_02046778(int slot) {
    return &gDwcConnectionSlots[slot];
}
