/* func_020318d8: write u32 at data_0219acd8+0xc. */

extern char data_0219acd8[];

void func_020318d8(void *p) {
    *(void **)(data_0219acd8 + 0xc) = p;
}
