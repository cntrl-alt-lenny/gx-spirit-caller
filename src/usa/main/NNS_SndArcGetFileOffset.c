/* NNS_SndArcGetFileOffset: clone of NNS_SndArcGetFileAddress; reads field at +0xc instead of +0x14. */

extern char *data_021a5720;

unsigned int NNS_SndArcGetFileOffset(unsigned int idx) {
    char *base = data_021a5720;
    char *arr  = *(char **)(base + 0x84);
    if (idx >= *(unsigned int *)(arr + 0x8)) return 0;
    return *(unsigned int *)(arr + idx * 0x10 + 0xc);
}
