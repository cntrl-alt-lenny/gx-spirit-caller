/* func_02093534: read u16 at data_021a65f0+0x0. */

extern char data_021a65f0[];

unsigned int func_02093534(void) {
    return *(unsigned short *)data_021a65f0;
}
