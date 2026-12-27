/* Return bits 16 to 30 of the next seed. */
extern unsigned int data_02102aa0;

int func_020a991c(void) {
    unsigned int s = data_02102aa0;
    s = s * 0x41c64e6d + 12345;
    data_02102aa0 = s;
    return (s >> 16) & 0x7fff;
}
