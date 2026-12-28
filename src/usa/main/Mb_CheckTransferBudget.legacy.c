typedef unsigned int u32;

/* Checks that a parent/child frame exchange fits in the 0x15e0 time budget. */
int Mb_CheckTransferBudget(u32 parentSize, u32 childSize, int childCount) {
    if (parentSize > 0x1fe || parentSize < 0xe4) {
        return 0;
    }
    if (childSize > 0x10 || childSize < 0x8) {
        return 0;
    }
    return (int)(0x14a + (parentSize + 0x26) * 4 + childCount * ((childSize + 0x20) * 4 + 0x70)) < 0x15e0;
}
