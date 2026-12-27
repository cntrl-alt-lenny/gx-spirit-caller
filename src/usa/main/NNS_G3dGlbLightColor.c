extern unsigned int data_021a1880[];

void NNS_G3dGlbLightColor(unsigned int a, unsigned int b) {
    data_021a1880[a] = b | (a << 30);
}
