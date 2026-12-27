extern char *gSndArcCurrent;

unsigned int NNS_SndArcGetFileAddress(unsigned int idx) {
    char *base = gSndArcCurrent;
    char *arr = *(char **)(base + 0x84);

    if (idx >= *(unsigned int *)(arr + 0x8)) {
        return 0;
    }
    return *(unsigned int *)(arr + idx * 0x10 + 0x14);
}
