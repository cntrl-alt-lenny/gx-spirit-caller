unsigned int get48bits_2(volatile unsigned short *p) {
    (void)p[0];
    return (unsigned int)p[-1] << 16;
}
