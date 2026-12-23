/* func_02089024: clone of func_02088f3c; reads field at +0xc instead of +0x14. */

extern char *data_021a5720;

unsigned int func_02089024(unsigned int idx) {
    char *base = data_021a5720;
    char *arr  = *(char **)(base + 0x84);
    if (idx >= *(unsigned int *)(arr + 0x8)) return 0;
    return *(unsigned int *)(arr + idx * 0x10 + 0xc);
}
