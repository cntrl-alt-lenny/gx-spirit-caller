extern void func_ov022_021ab3d0(int rgb555, int *h_out, int *s_out, int *v_out);
extern unsigned short func_ov022_021ab4e8(int h, int s, int v);
void func_ov022_021ab680(unsigned short *src, unsigned short *dst, unsigned int packed) {
    int i = 0;
    int count = (unsigned short)packed;
    int amount = (unsigned short)(packed >> 16);
    int adjust = amount - 0x100;
    int h, s, v;
    for (; i < count; i++) {
        func_ov022_021ab3d0(*src, &h, &s, &v);
        s += adjust;
        s = s <= 0 ? 0 : s;
        s = s > 255 ? 255 : s;
        *dst++ = func_ov022_021ab4e8(h, s, v);
        src++;
    }
}



