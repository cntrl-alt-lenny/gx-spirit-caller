extern unsigned char data_02104e6c[];
extern void func_0200a788(int *buf);
extern void Copy32(void *src, void *dst, int size);

int func_0200a90c(void) {
    unsigned char *base = data_02104e6c;
    int buf[2];
    int changed = 0;
    int i;

    func_0200a788(buf);
    for (i = 0; i < 2; i++) {
        if ((buf[i] ^ ((int *)(base + 0x18a8))[i]) != 0) {
            changed = 1;
            break;
        }
    }
    Copy32(buf, base + 0x18a8, 8);
    return changed;
}
