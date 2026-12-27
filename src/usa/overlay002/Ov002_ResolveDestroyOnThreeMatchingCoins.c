/* Toss three coins. Only counts of three or zero lead to destruction. */
struct Self0222d2f8 {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short row : 5;
    unsigned short _pad : 10;
};

extern char data_ov002_022ce1a8[];
extern char data_ov002_022d0d8c[];
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_GetSlotMaskWhere(void *effect, int test);
extern int Ov002_DestroySlots(int a, int b);
extern int Ov002_FitsSlotOwnAffectedMonster(void *effect, int player, int targetSlot);

int Ov002_ResolveDestroyOnThreeMatchingCoins(struct Self0222d2f8 *self) {
    int v = *(int *)(data_ov002_022ce1a8 + 0x5a8);
    int cbret;

    switch (v) {
    case 0x7f:
        goto handle_7f;
    case 0x80:
        break;
    default:
        goto ret0_alt;
    }
    {
        int b0 = self->b0;
        int row = self->row;
        Ov002_RequestCoinToss(b0, row, 3, 1);
    }
    return 0x7f;

handle_7f:
    if (*(unsigned short *)(data_ov002_022d0d8c + 0xb2) == 3) {
        cbret = Ov002_GetFittingSlots(self);
        Ov002_DestroySlots((int)self, cbret);
        goto ret0_shared;
    }
    if (*(unsigned short *)(data_ov002_022d0d8c + 0xb2) == 0) {
        cbret = Ov002_GetSlotMaskWhere(self, (int)Ov002_FitsSlotOwnAffectedMonster);
        Ov002_DestroySlots((int)self, cbret);
    }
ret0_shared:
    return 0;
ret0_alt:
    return 0;
}
