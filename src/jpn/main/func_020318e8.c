/* func_020318e8: write u32 at data_0219acd8+0x10. */

extern char data_0219acd8[];

void func_020318e8(void *p) {
    *(void **)(data_0219acd8 + 0x10) = p;
}
