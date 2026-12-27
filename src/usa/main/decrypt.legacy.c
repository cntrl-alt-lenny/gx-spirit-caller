extern void CPSi_rc4_crypt(void *ctx, int data, int length);

int decrypt(char *p, int b, int c) {
    CPSi_rc4_crypt(p + 0x1e0, b, c);
    return c;
}
