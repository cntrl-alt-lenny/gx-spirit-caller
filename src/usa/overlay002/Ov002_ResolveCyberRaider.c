#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1, slot:5, rest:10; u16 pad:6, value:9, tail:1; u16 pad6[3]; u16 state; };
struct Node;
struct node;

extern int Ov002_ResolveDestroyTarget(void *effect, int arg);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void Ov002_ChangeEquipTarget(int arg0, int arg1);
int Ov002_ResolveCyberRaider(struct Self *self, int arg) {
    int packed;
    switch (self->state) {
    case 1:
        return Ov002_ResolveDestroyTarget(self, arg);
    case 2:
    {
        Ov002Slot *e = data_ov002_022cf08c.players[self->side & 1].slots;
        if (self->value != e[self->slot].card.index * 2 + e[self->slot].card.player) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            packed = Ov002_GetTargetSlot((struct node *)self, 0);
            int a = packed & 0xff;
            int b = ((u16)packed >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot((int)self, a, b)) {
                Ov002_ChangeEquipTarget(packed & 0xffff, (u16)((u8)self->side | ((u8)self->slot << 8)));
            }
        }
        return 0;
    }
    }
    return 0;
}
