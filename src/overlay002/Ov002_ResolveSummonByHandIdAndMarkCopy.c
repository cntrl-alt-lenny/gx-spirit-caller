typedef struct {
    unsigned short field0;
    unsigned short bit0 : 1;
    unsigned short pad2rest : 15;
    unsigned short pad4_0 : 6;
    unsigned short val4 : 9;
    unsigned short pad4_15 : 1;
    unsigned short field6;
    unsigned short field8;
} T02237e94;

extern unsigned char data_ov002_022cf16c[];

extern int Ov002_FindInHandById(int player, int b);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int q);
extern int func_ov002_021ca3f0(int a, int b);
extern void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kind, unsigned short value);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveSummonByHandIdAndMarkCopy(T02237e94 *p, int q) {
    int idx;

    idx = Ov002_FindInHandById(p->bit0, p->field0);
    if (idx < 0) {
        return 0;
    }

    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, q) == 0) {
        return 0;
    }

    if (func_ov002_021ca3f0(p->bit0, p->field0) == 0) {
        return 0;
    }

    Ov002_QueueAddSlotEffectForCopy(p->val4, p->field0, 1, p->field8);

    {
        unsigned short field2raw = *(unsigned short *)((unsigned char *)p + 2);
        int side = (int)((unsigned int)(field2raw << 31) >> 31);
        unsigned char *arr = data_ov002_022cf16c + (side & 1) * 0x868 + 0x120 + idx * 4;
        func_ov002_0227adb8(side, arr, 1, (unsigned int)p->field0 << 16);
    }

    return 0;
}
