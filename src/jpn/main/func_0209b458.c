/* func_0209b458: write u32 at data_021a8358+0x20. */

extern char data_021a8358[];

void func_0209b458(void *p) {
    *(void **)(data_021a8358 + 0x20) = p;
}
