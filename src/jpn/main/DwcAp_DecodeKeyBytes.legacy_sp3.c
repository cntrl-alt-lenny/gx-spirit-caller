extern unsigned char data_020bebf0[];
extern unsigned char gDwcApKeyNibbleTable[];
extern signed char *gDwcApKeyFirstTableXorPointer;
extern signed char *gDwcApKeyPostShuffleXorKey;
extern void func_02094688(const void *src, void *dst, unsigned int size);

void DwcAp_DecodeKeyBytes(unsigned char *in, unsigned char *out) {
    unsigned char tmp[13];
    int i;

    for (i = 0; i < 13; i++) {
        out[i] = in[i] ^ in[i % 7 + 13];
    }
    for (i = 0; i < 7; i++) {
        out[i + 3] ^= in[i + 13];
    }
    for (i = 0; i < 13; i++) {
        out[i] ^= gDwcApKeyFirstTableXorPointer[i];
    }
    func_02094688(out, tmp, 13);
    for (i = 0; i < 13; i++) {
        out[data_020bebf0[i]] = tmp[i];
    }
    for (i = 0; i < 13; i++) {
        out[i] ^= gDwcApKeyPostShuffleXorKey[i];
    }
    for (i = 0; i < 13; i++) {
        int b = out[i];
        out[i] = (gDwcApKeyNibbleTable[(b >> 4) & 0xf] << 4) | gDwcApKeyNibbleTable[b & 0xf];
    }
    for (i = 0; i < 3; i++) {
        out[i] = out[i] ^ out[i + 6];
        out[i + 3] = out[i + 3] ^ out[i + 9];
        out[i + 6] = out[i + 6] ^ out[i + 3];
        out[i + 9] = out[i + 9] ^ out[i];
        out[12] = out[12] ^ out[i];
    }
}
