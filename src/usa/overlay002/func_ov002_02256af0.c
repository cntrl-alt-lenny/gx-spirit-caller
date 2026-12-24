extern char data_ov002_022d008c[];
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c8[];
extern int func_ov002_021b9dec(int, int);
extern int func_ov002_021d9054(int, int, int);
extern void func_ov002_021d8fd0(int, int, int);

int func_ov002_02256af0(void)
{
    int p, i, offset;
    char *q;
    unsigned int flags;
    unsigned short count;
    if (*(int *)(data_ov002_022d008c + 0xcf8) == 7) return 0;
    p = *(int *)(data_ov002_022d008c + 0xcec);
    offset = (p & 1) * 0x868;
    q = data_ov002_022cf08c + offset;
    for (i = 0; i <= 4; i++, q += 0x14) {
        if (func_ov002_021b9dec(p, i) == 0x1810 && *(unsigned short *)(q + 0x38) != 0) {
            flags = *(unsigned int *)(q + 0x40);
            if (!(((flags >> 1) | (flags >> 2)) & 1) && *(int *)(data_ov002_022d008c + 0xcf0) + 1 != (unsigned short)(*(unsigned int *)(q + 0x3c) >> 16)) {
                count = (unsigned short)*(unsigned int *)(data_ov002_022cf0c8 + offset + i * 0x14);
                func_ov002_021d9054(p, i, 1);
                func_ov002_021d8fd0(p, i, (unsigned short)(count + 1) | ((unsigned short)(*(int *)(data_ov002_022d008c + 0xcf0) + 1) << 16));
                return 1;
            }
        }
    }
    return 0;
}
