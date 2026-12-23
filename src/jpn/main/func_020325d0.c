/* func_020325d0: write u32 at data_0219b1d8+0x0. */

extern char data_0219b1d8[];

void func_020325d0(void *p) {
    *(void **)data_0219b1d8 = p;
}
