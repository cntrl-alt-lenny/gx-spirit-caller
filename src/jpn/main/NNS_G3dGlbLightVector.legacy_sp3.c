extern unsigned int data_021a1858[];

void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z) {
    data_021a1858[a] = ((x >> 3) & 0x3ff) | (((y >> 3) & 0x3ff) << 10) | (((z >> 3) & 0x3ff) <<
        20) | (a << 30);
}
