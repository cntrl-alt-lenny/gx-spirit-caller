/* NNS_SndArcGetFileSize: clone of NNS_SndArcGetFileAddress / NNS_SndArcGetFileOffset family at
 * field offset +0x10 (vs +0x14 / +0xc). Bounds-checked struct-array
 * lookup via gSndArcCurrent.
 */

extern char *gSndArcCurrent;

unsigned int NNS_SndArcGetFileSize(unsigned int idx) {
    char *base = gSndArcCurrent;
    char *arr  = *(char **)(base + 0x84);
    if (idx >= *(unsigned int *)(arr + 0x8)) return 0;
    return *(unsigned int *)(arr + idx * 0x10 + 0x10);
}
