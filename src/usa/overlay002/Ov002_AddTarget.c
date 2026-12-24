#include "../game/ov002_duel.h"

typedef struct { u16 side:1; u16 slot:4; u16 card:9; u16 kind:2; } Entry;
struct Self { char pad[4]; struct { u16 pad:6; u16 field:9; u16 rest:1; } f4; union { u16 raw; struct { u16 low:8; u16 count:8; } b; } f6; Entry entries[1]; };

extern char data_ov002_022ce1a8[];
extern void func_ov002_0223da14(struct Self *self, unsigned int side, unsigned int slot);
extern void func_ov002_021d860c(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_GetSlotCardId(int side, int slot);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
void Ov002_AddTarget(struct Self *self, int side, int slot) {
    unsigned int index = self->f6.b.low;
    int card;
    if (index < 5) {
        func_ov002_0223da14(self, side, slot);
    } else if (index == 5) {
        *(u16 *)((char *)self + index * 2 + 8) = *(int *)(data_ov002_022ce1a8 + 0x494);
    }
    func_ov002_021d860c(side, slot, data_ov002_022cf08c.players[side & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[side & 1].slots[slot].card.player, self->f6.b.low);
    self->f6.raw = (self->f6.raw & ~0xff) | (((u16)(self->f6.b.low + 1)) & 0xff);
    if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) return;
    if (slot > 4) return;
    card = Ov002_GetSlotCardId(side, slot);
    if (card != 0x1596 && card != 0x1598) return;
    Ov002_QueueAddSlotEffect(side, slot, 0x1596, 2, self->f4.field);
}
