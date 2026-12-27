#include "../game/ov002_duel.h"

struct node;
struct Node;
struct Ov002Self;
struct Card { u16 id; u16 side:1; u16 kind:5; u16 rest0:10; u16 pad:2; u16 flag:1; u16 rest:13; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
/* The 0x7f path forwards incoming r1, unused by the one-argument C callee. */
extern int Ov002_ResolveEquipTarget(struct Card *effect, int unused);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
int Ov002_ResolveDShield(struct Card *self, int arg1) {
    int pair, side, kind;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (!self->flag && Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            pair = Ov002_GetTargetSlot((struct node *)self, 0);
            side = (u8)pair;
            kind = (u8)((u16)pair >> 8);
            if (data_ov002_022cf08c.players[side & 1].slots[kind].active != 0 &&
                data_ov002_022cf08c.players[side & 1].slots[kind].value == 0)
                Ov002_TryChangePosition((struct Ov002Self *)self, side, kind, 0, 1);
        }
        return 0x7f;
    case 0x7f:
        return Ov002_ResolveEquipTarget(self, arg1);
    default:
        return 0;
    }
}
