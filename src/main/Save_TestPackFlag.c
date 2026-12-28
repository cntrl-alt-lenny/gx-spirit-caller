/* A part of gSave, which the original addresses by a label of its own. */
extern struct {
    char pad00[0x874];
    int packFlags;                    /* gSave.collectedPacks */
} data_02105f3c;

/* A flag of a pack of cards, 0 for the first pack. The result is its bit, not 1. */
int Save_TestPackFlag(unsigned int pack) {
    return data_02105f3c.packFlags & (1 << pack);
}
