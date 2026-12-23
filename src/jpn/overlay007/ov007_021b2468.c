/* func_ov007_021b2468: zero-fill ov007 data + clear 2 fields, return 1. */

extern void Fill32(unsigned int value, void *dest, int size_bytes);
extern char data_ov007_022333d0[];

int func_ov007_021b2468(void *obj) {
    Fill32(0, data_ov007_022333d0, 0x50);
    *(int *)((char *)obj + 0x34) = 0;
    *(int *)((char *)obj + 0x38) = 0;
    return 1;
}
