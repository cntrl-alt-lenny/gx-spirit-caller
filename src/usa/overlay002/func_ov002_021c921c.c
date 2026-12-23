extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int func_ov002_021c8d58(int a, int b, int *out);
extern int func_ov002_021b9dec(int a, int b);

unsigned int func_ov002_021c921c(unsigned int a, unsigned int b)
{
    int out;
    int r4 = func_ov002_021c8d58(a, b, &out);
    if (out == 0) {
        int v = func_ov002_021b9dec(a, b);
        if (v == 0x18c7 || v == 0x19ef) {
            unsigned int x = *(unsigned int *)(data_ov002_022cf0cc + (a & 1) * 0x868 + b * 0x14);
            unsigned int h = *(unsigned short *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14);
            if ((h & ~((x >> 6) & 1)) & ~(((x >> 1) | (x >> 2)) & 1)) {
                return (1 << r4) | 0x78;
            }
        }
    }
    return 1 << r4;
}
