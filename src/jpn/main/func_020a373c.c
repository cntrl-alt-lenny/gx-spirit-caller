/* func_020a373c: write u16 to data_021a9820+0x6. */

extern char data_021a9820[];

void func_020a373c(unsigned int v) {
    *(unsigned short *)(data_021a9820 + 0x6) = (unsigned short)v;
}
