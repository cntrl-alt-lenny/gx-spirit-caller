/* Ov002_ResolveDestroyOnThreeMatchingCoins: dispatch on CE288->f_5a8 (data_ov002_022ce288+0x5a8).
 * v==0x80: submit a kind-21 request via Ov002_RequestCoinToss(b0,row,3,1) and
 * return 0x7f. v==0x7f: check data_ov002_022d0e6c+0xb2 (u16); if ==3 call
 * Ov002_GetFittingSlots(self) and forward the result to
 * Ov002_DestroySlots(self, result); else if ==0, do the same via
 * Ov002_GetSlotMaskWhere(self, &Ov002_FitsSlotOwnAffectedMonster). Otherwise (neither v
 * value) return 0. */
struct Self0222d2f8 {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short row : 5;
    unsigned short _pad : 10;
};

extern char data_ov002_022ce288[];
extern char data_ov002_022d0e6c[];
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_GetSlotMaskWhere(void *effect, int test);
extern int Ov002_DestroySlots(int a, int b);
extern int Ov002_FitsSlotOwnAffectedMonster(void *effect, int player, int targetSlot);

int Ov002_ResolveDestroyOnThreeMatchingCoins(struct Self0222d2f8 *self) {
    int v = *(int *)(data_ov002_022ce288 + 0x5a8);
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
    if (*(unsigned short *)(data_ov002_022d0e6c + 0xb2) == 3) {
        cbret = Ov002_GetFittingSlots(self);
        Ov002_DestroySlots((int)self, cbret);
        goto ret0_shared;
    }
    if (*(unsigned short *)(data_ov002_022d0e6c + 0xb2) == 0) {
        cbret = Ov002_GetSlotMaskWhere(self, (int)Ov002_FitsSlotOwnAffectedMonster);
        Ov002_DestroySlots((int)self, cbret);
    }
ret0_shared:
    return 0;
ret0_alt:
    return 0;
}
