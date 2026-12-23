/* func_02099efc: read u16 at data_021a82b4+0xc. */

extern char data_021a82b4[];

unsigned int func_02099efc(void) {
    return *(unsigned short *)(data_021a82b4 + 0xc);
}
