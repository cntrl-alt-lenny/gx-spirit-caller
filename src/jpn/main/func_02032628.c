/* func_02032628: write u32 at data_0219b1f4+0x0. */

extern char data_0219b1f4[];

void func_02032628(void *p) {
    *(void **)data_0219b1f4 = p;
}
