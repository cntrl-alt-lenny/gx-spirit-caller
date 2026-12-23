/* func_0207403c: write u32 at data_0219ee28+0x0. */

extern char data_0219ee28[];

void func_0207403c(void *p) {
    *(void **)data_0219ee28 = p;
}
