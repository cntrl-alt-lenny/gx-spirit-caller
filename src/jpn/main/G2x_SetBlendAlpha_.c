void G2x_SetBlendAlpha_(int *reg, int planes1, int planes2, int weight1, int weight2) {
    *reg = (planes1 | 0x40) | (planes2 << 8) | ((weight1 | (weight2 << 8)) << 16);
}
