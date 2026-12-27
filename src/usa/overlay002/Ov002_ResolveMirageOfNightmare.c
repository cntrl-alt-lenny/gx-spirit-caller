#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    struct { u16 player:1; u16 index:5; u16 rest:10; } f2;
    struct { u16 a:2; u16 disabled:1; u16 b:3; u16 value:9; u16 c:1; } f4;
};

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);
int Ov002_ResolveMirageOfNightmare(struct Self *self) {
    if (self->f4.disabled) return 0;
    if (self->f4.value != (data_ov002_022cf08c.players[self->f2.player & 1].slots[self->f2.index].card.index * 2 + data_ov002_022cf08c.players[self->f2.player & 1].slots[self->f2.index].card.player)) return 0;
    if (data_ov002_022cf08c.turnPlayer != self->f2.player) {
        int n = 4 - data_ov002_022cf08c.players[self->f2.player & 1].handCount;
        if (n != 0 && Ov002_DrawCards(self->f2.player, n) != 0)
            Ov002_QueueAddSlotEffect(self->f2.player, self->f2.index, self->id, 0x11, (u16)n);
    } else {
        int n = Ov002_GetSlotEffectValue(self->f2.player, self->f2.index, self->id);
        if (n > 0) Ov002_RequestRandomDiscard(self->f2.player, 0, n);
    }
    return 0;
}
