extern int DwcAp_DecodeBase64Char(unsigned int c);

int DwcAp_DecodeBase64(unsigned char *src, unsigned char *dst, unsigned int len, unsigned int cap) {
    int full, rem;
    int size = len * 3 / 4;
    unsigned int bits;
    int i, j, k;
    unsigned int word;
    unsigned int tail;
    if (cap >= size) {
        rem = len & 3;
        full = len - rem;
    } else {
        return -1;
    }
    for (i = 0; i < full; i += 4) {
        bits = 0;
        for (j = 0; j < 4; j++) {
            bits |= (unsigned int)DwcAp_DecodeBase64Char(src[i + j]) << ((3 - j) * 6);
        }
        word = bits;
        for (k = 0; k < 3; k++) {
            dst[i / 4 * 3 + k] = ((unsigned char *)&word)[2 - k];
        }
    }
    if (rem != 0) {
        bits = 0;
        tail = 0;
        for (j = 0; j < rem; j++) {
            bits |= (unsigned int)DwcAp_DecodeBase64Char(src[full + j]) << ((3 - j) * 6);
            tail |= bits;
        }
        for (j = 0; j < rem; j++) {
            dst[full * 3 / 4 + j] = ((unsigned char *)&tail)[2 - j];
        }
    }
    return size;
}
