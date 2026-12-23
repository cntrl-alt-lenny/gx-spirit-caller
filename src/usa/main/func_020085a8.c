/* func_020085a8: write u32 at data_02104e5c+0x0. */

extern char data_02104e5c[];

void func_020085a8(void *p) {
    *(void **)data_02104e5c = p;
}
