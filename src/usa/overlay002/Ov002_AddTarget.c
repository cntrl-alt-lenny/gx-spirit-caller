#include "../game/ov002_duel.h"

typedef struct { u16 side:1; u16 slot:4; u16 card:9; u16 kind:2; } Entry;
struct Self { char pad[4]; struct { u16 pad:6; u16 field:9; u16 rest:1; } f4; union { u16 raw; struct { u16 low:8; u16 count:8; } b; } f6; Entry entries[1]; };

extern char data_ov002_022ce1a8[];
extern void Ov002_StoreFieldTargetCopy(struct Self *self, unsigned int side, unsigned int slot);
extern void func_ov002_021d860c(int player, int area, int copy, int index);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
void Ov002_AddTarget(struct Self *effect, int player, int slot) {
    unsigned int index = effect->f6.b.low;
    int card;
    if (index < 5) {
        Ov002_StoreFieldTargetCopy(effect, player, slot);
    } else if (index == 5) {
        *(u16 *)((char *)effect + index * 2 + 8) = *(int *)(data_ov002_022ce1a8 + 0x494);
    }
    func_ov002_021d860c(player, slot,
            data_ov002_022cf08c.players[player & 1].slots[slot].card.index * 2 +
            data_ov002_022cf08c.players[player & 1].slots[slot].card.player, effect->f6.b.low);
    effect->f6.raw = (effect->f6.raw & ~0xff) | (((u16)(effect->f6.b.low + 1)) & 0xff);
    if (data_ov002_022cf08c.players[player & 1].slots[slot].active == 0) return;
    if (slot > 4) return;
    card = Ov002_GetSlotCardId(player, slot);
    if (card != 0x1596 && card != 0x1598) return;
    Ov002_QueueAddSlotEffect(player, slot, 0x1596, 2, effect->f4.field);
}
