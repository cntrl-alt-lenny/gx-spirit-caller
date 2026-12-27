#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 side:1;
    u16 slot:5;
    u16 rest:10;
    u16 pad4:2;
    u16 flag:1;
    u16 pad5:3;
    u16 id:9;
    u16 pad6:1;
} Self;
struct node;
struct Ov002Self;

extern int Ov002_IsTargetStillThere(Self *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern void func_ov002_021d9054(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
int Ov002_ResolveSparkBlaster(Self *self) {
    int lo, hi;
    int pair;
    Ov002Slot *entry;
    if (self->flag == 0 && Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        pair = Ov002_GetTargetSlot((struct node *)self, 0);
        lo = pair & 0xff;
        hi = ((u16)pair >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot((int)self, lo, hi) != 0)
            Ov002_TryChangePosition((struct Ov002Self *)self, lo, hi, 0, 1);
    }
    entry = data_ov002_022cf08c.players[self->side & 1].slots;
    if (self->id != entry[self->slot].card.index * 2 + entry[self->slot].card.player)
        return 0;
    func_ov002_021d9054(self->side, self->slot, 1);
    if (Ov002_GetSlotCounterBelowLimit(self->side, self->slot) + 1 >= 3)
        Ov002_DestroySlotByCardId(self->side, self->slot, 0, 0);
    return 0;
}
