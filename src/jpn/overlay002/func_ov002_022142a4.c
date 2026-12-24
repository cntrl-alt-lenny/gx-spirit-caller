#include "../game/ov002_duel.h"

typedef struct Card {
    u16 id;
    u16 side:1; u16 slot:5; u16 kind:6; u16 pad2:4;
    u16 pad4:6; u16 value:9; u16 pad4b:1;
    u16 pad[9];
    u16 effect;
    u16 owner:1; u16 unused:15;
} Card;

extern int func_ov002_021b3538(int player, int idx);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_CanOpposingCardDestroySlot(int a, int b, u16 c, int d, int e);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_DealEffectDamage(Card *card, int side, int amount);
/* These hubs ignore their formal argument; this caller passes none. */
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int func_ov002_02219e8c(Card *self, int arg1);
int func_ov002_022142a4(Card *self, int arg1) {
    int player, idx;
    int pair;
    Ov002Slot *slot;
    if (self->kind == 2) {
        slot = data_ov002_022cf08c.players[self->side & 1].slots;
        if (self->value != slot[self->slot].card.index * 2 + slot[self->slot].card.player) return 0;
        func_ov002_021e2a4c();
        pair = func_ov002_021b3538(self->side, self->slot);
        player = (u8)pair;
        idx = (u8)((u16)pair >> 8);
        if (self->id == 0x1286) Ov002_DestroySlotByCardId(self->side, self->slot, 0, 0);
        if (Ov002_CanOpposingCardDestroySlot(player, idx, self->id, self->slot, 1)) {
            if (!Ov002_IsUnaffectedBySpell(player, idx, player != self->side))
                Ov002_DestroySlotByCardId(player, idx, player != self->side, self->id);
        }
        if (self->id == 0x1286)
            Ov002_DealEffectDamage(self, 1 - self->side, Ov002_GetSlotAttack(player, idx));
        func_ov002_021e2b6c();
        return 0;
    }
    return func_ov002_02219e8c(self, arg1);
}
