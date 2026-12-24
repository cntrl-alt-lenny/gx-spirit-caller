extern unsigned int func_ov002_0227d508(int arg0, int arg1);
extern int func_ov002_0227d594(int a, int b, int c);
extern int func_ov002_0227d760(int a, int b, int c);
extern void Ov002_ComputeCardStats(int a, int b, int *out);
extern int Card_GetAttack(int unused0);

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
        Ov002_ComputeCardStats((unsigned char)result, (unsigned char)((unsigned short)result >> 8), stats);
        if (card == 0x1388 || card == 0x1654 || card == 0x1688) {
            if (stats[7] > 0) return result;
        }
        if (stats[4] < 6) {
            if (Card_GetAttack(card) > stats[5]) return result;
        }
    }
    return -1;
}
