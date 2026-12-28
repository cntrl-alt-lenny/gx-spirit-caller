void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2) {
    *(volatile unsigned int *)reg = (planes1 | 0x40) | (planes2 << 8) | ((weight1 | (weight2 << 8)) << 16);
}
