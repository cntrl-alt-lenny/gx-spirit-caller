#include "../game/ov002_duel.h"

struct Arg {
    u16 id;
    u16 side:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
    u16 pad:6; u16 number:9; u16 top:1;
};
struct Node;
struct node;

extern int Card_IsToken(int id);
extern int Ov002_GetSlotController(int self, int idx, int mode);
extern int Ov002_RemoveSlotAndKeepEffects(struct Arg *arg, int side, int index, int flags);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);

int Ov002_ResolveRemoveTargetKeepingEffects(struct Arg *self) {
    int side, slot;
    int number, a, b;
    int pair;
    if (self->mode == 3) {
        if (self->number != data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.index * 2 +
                            data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card.player) return 0;
        if (data_ov002_022cf08c.players[self->side & 1].slots[self->slot].active == 0) return 0;
        if (data_ov002_022cf08c.players[self->side & 1].slots[self->slot].value != 0) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            pair = Ov002_GetTargetSlot((struct node *)self, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (Ov002_EffectStillFitsSlot((int)self, side, slot)) {
                number = data_ov002_022cf08c.players[side & 1].slots[slot].card.index * 2 +
                         data_ov002_022cf08c.players[side & 1].slots[slot].card.player;
                if (!Ov002_RemoveSlotAndKeepEffects(self, side, slot, 0x2000)) return 0;
                if (!Card_IsToken(data_ov002_022cf08c.players[side & 1].slots[slot].card.id)) {
                    a = data_ov002_022cf08c.players[side & 1].slots[slot].value;
                    b = data_ov002_022cf08c.players[side & 1].slots[slot].active;
                    Ov002_AddPlayerEffect(self->side, self->id, 0x41,
                        (u16)((number << 3) + (Ov002_GetSlotController(side, slot, 1) << 2) + (a << 1) + b));
                    Ov002_AddPlayerEffect(self->side, self->id, 2, 0);
                }
            }
        }
        return 0;
    }
    return 0;
}
