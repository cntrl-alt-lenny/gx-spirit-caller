extern void GsReport_SwapBytes(unsigned char *a, unsigned char *b);

void GsReport_EncryptBytes(unsigned char *key, int keylen, unsigned char *data, int len) {
    unsigned char s[256];
    short n;
    unsigned char k, j, i;
    for (n = 0; n < 256; n++) {
        s[n] = n;
    }
    k = 0;
    j = 0;
    for (n = 0; n < 256; n++) {
        j = (j + (s[n] + key[k])) % 256;
        k = (k + 1) % keylen;
        GsReport_SwapBytes(&s[n], &s[j]);
    }
    k = 0;
    j = 0;
    for (n = 0; n < len; n++) {
        k = (k + data[n] + 1) % 256;
        j = (s[k] + j) % 256;
        GsReport_SwapBytes(&s[k], &s[j]);
        data[n] ^= s[(unsigned char)((s[k] + s[j]) % 256)];
    }
}

