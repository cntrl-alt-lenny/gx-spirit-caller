/* Bounds-checked struct-array lookup via data_021a5720. */

extern char *data_021a5720;

unsigned int func_02088ffc(unsigned int idx) {
    char *base = data_021a5720;
    char *arr  = *(char **)(base + 0x84);
    if (idx >= *(unsigned int *)(arr + 0x8)) return 0;
    return *(unsigned int *)(arr + idx * 0x10 + 0x10);
}
