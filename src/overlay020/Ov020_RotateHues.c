typedef unsigned short u16;
extern void Ov020_Rgb555ToHsv(int rgb555, int *h_out, int *s_out, int *v_out);
extern u16 Ov020_HsvToRgb555(int h, int s, int v);
void Ov020_RotateHues(u16 *src, u16 *dst, unsigned int packed) {
    int h, s, v;
    int i;
    int count = (u16)packed;
    u16 offset = packed >> 16;
    for (i = 0; i < count; i++) {
        Ov020_Rgb555ToHsv(*src++, &h, &s, &v);
        h = (h + offset) % 360;
        *dst++ = Ov020_HsvToRgb555(h, s, v);
    }
}
