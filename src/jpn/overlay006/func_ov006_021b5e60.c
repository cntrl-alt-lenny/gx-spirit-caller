extern int func_ov006_021b7f5c(char *base);
extern short data_ov006_0224f2c8[];
extern short data_ov006_0224f2e0[][7];
int func_ov006_021b5e60(char *base) {
    int i, j;
    short *src;
    char *dst;
    func_ov006_021b7f5c(base);
    src = data_ov006_0224f2e0[0];
    dst = base;
    for (i = 0; i < 5; i++) {
        if (i != 0) {
            ((short *)(base + 0x6244))[i] = data_ov006_0224f2c8[i];
            for (j = 0; j < 7; j++) {
                ((short *)(dst + 0x624e))[j] = src[j];
            }
        }
        src += 7;
        dst += 14;
    }
    return 1;
}
