extern unsigned int func_ov002_0227d508(int arg0, int arg1);
extern int func_ov002_0227d594(int a, int b, int c);
extern int func_ov002_0227d760(int a, int b, int c);
extern void func_ov002_021c4bbc(int a, int b, int *out);
extern int func_0202b89c(int unused0);

int func_ov002_0227d608(int a, int card, int mode, int count, unsigned short *list) {
    int stats[11];
    int flag = mode == 0;
    unsigned int mask = func_ov002_0227d508(a, flag);
    int i;
    int result;
    for (i = 0; i < count; i++) {
        int packed = list[i];
        mask &= ~(1 << ((unsigned char)(packed >> 8) + (unsigned char)packed * 16));
    }
    result = func_ov002_0227d594(a, flag, mask);
    if (result != -1) return result;
    result = func_ov002_0227d760(a, flag, mask);
    if (result != -1) {
        func_ov002_021c4bbc((unsigned char)result, (unsigned char)((unsigned short)result >> 8), stats);
        if (card == 0x1388 || card == 0x1654 || card == 0x1688) {
            if (stats[7] > 0) return result;
        }
        if (stats[4] < 6) {
            if (func_0202b89c(card) > stats[5]) return result;
        }
    }
    return -1;
}
