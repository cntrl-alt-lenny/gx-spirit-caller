extern int Pack_GetPercent(int);

int Store_GetCollectedPacks(void) {
    int i;
    unsigned int mask = 0;
    for (i = 0; i < 0x1a; i++) {
        if (Pack_GetPercent(i + 1) >= 0x50) {
            mask |= 1u << i;
        }
    }
    return mask;
}
