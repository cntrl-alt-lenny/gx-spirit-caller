/* NNS_G3dTex4x4GetRequiredSize: u16 field at 0x1c, returned <<3. */
int NNS_G3dTex4x4GetRequiredSize(const unsigned short *p) {
    return (int)p[0x1c / 2] << 3;
}
