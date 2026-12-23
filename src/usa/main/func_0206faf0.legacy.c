extern unsigned char data_0219f182[];
extern unsigned int data_0219ee20;
extern unsigned char *func_0206fbf8(unsigned char *buf, int type, int *len);
extern int func_0206fbb8(int a0, unsigned a1, int a2, unsigned a3);
extern void func_02070348(unsigned char *buf, int len);

int func_0206faf0(void) {
    unsigned char *buf = data_0219f182;
    int len;
    unsigned char *p = func_0206fbf8(buf, 1, &len);

    if (data_0219ee20 != 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (unsigned short)(data_0219ee20 >> 16) >> 8;
        p[3] = data_0219ee20 >> 16;
        p[4] = (unsigned short)data_0219ee20 >> 8;
        p[5] = data_0219ee20;
        p += 6;
    }
    *p = 0xff;
    func_02070348(buf, func_0206fbb8(0, 0x12c, (int)(p + 1), (unsigned)((p + 1) - buf)) - (int)buf);
    return len;
}
