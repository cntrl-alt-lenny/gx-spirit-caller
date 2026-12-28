extern unsigned int gG3dGlobal_LightColors[];

void NNS_G3dGlbLightColor(unsigned int a, unsigned int b) {
    gG3dGlobal_LightColors[a] = b | (a << 30);
}
