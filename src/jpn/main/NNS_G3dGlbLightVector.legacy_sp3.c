extern unsigned int gG3dGlobal_LightVectors[];

void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z) {
    gG3dGlobal_LightVectors[a] = ((x >> 3) & 0x3ff) | (((y >> 3) & 0x3ff) << 10) | (((z >> 3) & 0x3ff) <<
        20) | (a << 30);
}
