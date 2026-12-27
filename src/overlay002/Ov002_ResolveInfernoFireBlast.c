#include "ov002_core.h"

extern void Ov002_AddPlayerEffect(int player, unsigned short f0, int kind, int fld);
extern int Ov002_GetTargetCopy(void *effect, int index);
extern int Card_GetAttack(int id);
extern int Ov002_DealEffectDamage(void *card, int side, int amount);
extern char data_ov002_022d0250[];

struct F6Bits6 { u16 pad:6; u16 field6:6; u16 rest:4; };
struct F4Bit2_2 { u16 pad:2; u16 bit2:1; u16 rest:13; };
struct SmallSlot2 { u16 id:13; u16 rest:3; };

int Ov002_ResolveInfernoFireBlast(struct Ov002Self *self) {
    struct F6Bits6 *f2bits = (struct F6Bits6 *)((char *)self + 2);
    struct F4Bit2_2 *f4bits = (struct F4Bit2_2 *)((char *)self + 4);
    if (f2bits->field6 != 0x23) {
        Ov002_AddPlayerEffect(self->b0, self->f0, 1, 0);
    }
    if (f4bits->bit2 != 0) return 0;
    {
        int idxResult = Ov002_GetTargetCopy(self, 0);
        struct SmallSlot2 *slot = (struct SmallSlot2 *)((char *)data_ov002_022d0250 + idxResult * 4);
        int r = Card_GetAttack(slot->id);
        Ov002_DealEffectDamage(self, 1 - self->b0, r);
    }
    return 0;
}
