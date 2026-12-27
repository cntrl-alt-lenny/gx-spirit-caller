/* Return bits 16 to 30 of the next seed. */
extern unsigned int data_021029c0;

int func_020a9828(void) {
    unsigned int s = data_021029c0;
    s = s * 0x41c64e6d + 12345;
    data_021029c0 = s;
    return (s >> 16) & 0x7fff;
}
