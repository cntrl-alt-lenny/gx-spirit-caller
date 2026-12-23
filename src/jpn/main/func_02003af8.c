extern char *data_02102b9c[];
extern void func_020021e0(unsigned int src, int x, int y, int count, int stride, void *dst, int step);
extern char *func_020038a0(int a, int b);

void func_02003af8(int *a0, int a1, int a2, int a3, int a4, int a5) {
    int stride;
    int kind;
    char *base = 0;
    if (data_02102b9c[0] != 0 || a1 < 0x80) {
        switch (a5) {
        case 8:
            stride = 0x20;
            base = data_02102b9c[34] + 0x80;
            kind = 4;
            break;
        case 10:
            stride = 0x32;
            base = data_02102b9c[36] + 0x80;
            kind = 5;
            break;
        case 12:
            stride = 0x48;
            base = data_02102b9c[38] + 0x80;
            kind = 6;
            break;
        case 14:
            stride = 0x62;
            base = data_02102b9c[40] + 0x80;
            kind = 7;
            break;
        case 16:
            stride = 0x80;
            base = data_02102b9c[42] + 0x80;
            kind = 8;
            break;
        }
        if (base == 0) return;
        func_020021e0((unsigned int)(base + stride * a1), a3, a4, a5, *a0, (void *)a2, kind);
    } else {
        func_020021e0((unsigned int)func_020038a0(a1, a5), a3, a4, a5, *a0, (void *)a2, a5 / 2);
    }
}


