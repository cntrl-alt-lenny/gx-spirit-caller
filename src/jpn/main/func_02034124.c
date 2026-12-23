/* func_02034124: write u32 at data_0219b1f8+0x0. */

extern char data_0219b1f8[];

void func_02034124(void *p) {
    *(void **)data_0219b1f8 = p;
}
