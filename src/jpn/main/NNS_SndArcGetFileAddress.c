/* NNS_SndArcGetFileAddress: bounds-checked struct-array lookup. Indexes into an
 * array of 0x10-byte structs (stride 16) and returns the field at +0x14.
 * If idx >= count, returns 0.
 */

extern char *data_021a5720;

unsigned int NNS_SndArcGetFileAddress(unsigned int idx) {
    char *base = data_021a5720;
    char *arr  = *(char **)(base + 0x84);
    if (idx >= *(unsigned int *)(arr + 0x8)) return 0;
    return *(unsigned int *)(arr + idx * 0x10 + 0x14);
}
