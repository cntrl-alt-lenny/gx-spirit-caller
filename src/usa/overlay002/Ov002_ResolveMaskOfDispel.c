#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1, slot:5, rest:10; u16 pad:6, value:9, tail:1; };
struct Node;
struct node;

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
int Ov002_ResolveMaskOfDispel(struct Self *self) {
    unsigned int slot, side;
    slot = self->slot;
    side = self->side;
    if (self->value != data_ov002_022cf08c.players[side & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[side & 1].slots[slot].card.player) return 0;
    if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot((struct node *)self, 0);
        int lo = packed & 0xff;
        int hi = ((u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot((int)self, lo, hi) != 0) {
            Ov002_QueueAddSlotEffect(lo, hi, (u16)((u8)self->side | ((u8)self->slot << 8)), 6, 0);
            return 0;
        }
    }
    return 0;
}
