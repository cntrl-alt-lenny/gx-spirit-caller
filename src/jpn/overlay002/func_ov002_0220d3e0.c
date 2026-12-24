/* func_ov002_0220d3e0: guard Ov002_CanSpecialSummon(bit0)==0 -> 0. If cf09c
 * per-player int is 0, resolve val=func_ov002_0223f5dc(self) and guard
 * Ov002_CountListableCards(bit0,f0,val)==0 -> 0. Else return 1. */
typedef unsigned short u16;
struct S0220d4d0F2 { u16 bit0 : 1; u16 pad : 15; };
struct S0220d4d0 { u16 f0; struct S0220d4d0F2 f2; };

extern char data_ov002_022cf09c[];
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_0223f5dc(struct S0220d4d0 *self);
extern int Ov002_CountListableCards(int bit0, unsigned short f0, int val);

int func_ov002_0220d3e0(struct S0220d4d0 *self, int unused1) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    if (*(int *)(data_ov002_022cf09c + (self->f2.bit0 & 1) * 0x868) == 0) {
        int val = func_ov002_0223f5dc(self);
        if (Ov002_CountListableCards(self->f2.bit0, self->f0, val) == 0)
            return 0;
    }
    return 1;
}
