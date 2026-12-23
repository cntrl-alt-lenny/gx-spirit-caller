/* func_02093100: read u16 at data_021a65e0+0x0. */

extern char data_021a65e0[];

unsigned int func_02093100(void) {
    return *(unsigned short *)data_021a65e0;
}
