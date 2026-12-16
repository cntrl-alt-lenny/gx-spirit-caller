extern unsigned char data_020bece4[];
extern unsigned char data_020becf4[];
extern signed char *data_020fe4e0;
extern signed char *data_020fe4e4;
extern void func_02094688(const void *src, void *dst, unsigned int size);

void func_0203f37c(unsigned char *in, unsigned char *out) {
    unsigned char tmp[13];
    int i;

    for (i = 0; i < 13; i++) {
        out[i] = in[i] ^ in[i % 7 + 13];
    }
    for (i = 0; i < 7; i++) {
        out[i + 3] ^= in[i + 13];
    }
    for (i = 0; i < 13; i++) {
        out[i] ^= data_020fe4e0[i];
    }
    func_02094688(out, tmp, 13);
    for (i = 0; i < 13; i++) {
        out[data_020bece4[i]] = tmp[i];
    }
    for (i = 0; i < 13; i++) {
        out[i] ^= data_020fe4e4[i];
    }
    for (i = 0; i < 13; i++) {
        int b = out[i];
        out[i] = (data_020becf4[(b >> 4) & 0xf] << 4) | data_020becf4[b & 0xf];
    }
    for (i = 0; i < 3; i++) {
        out[i] = out[i] ^ out[i + 6];
        out[i + 3] = out[i + 3] ^ out[i + 9];
        out[i + 6] = out[i + 6] ^ out[i + 3];
        out[i + 9] = out[i + 9] ^ out[i];
        out[12] = out[12] ^ out[i];
    }
}
